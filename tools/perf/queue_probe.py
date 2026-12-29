"""Nonblocking GPU queue completion observations during a 120-second opt_soak."""
from math import ceil
from statistics import median

from tools.analyze.pe import require
from tools.perf.opt_soak import SOAK

BEGIN=95_000
END=110_000
STRIDE=7
CAPACITY=8


def instrument(routes):
    mime,read=routes[SOAK]
    code=read().decode()
    require('frameRows.push(' in code and 'queueProbe' not in code,'missing frame probe or duplicate queue probe')
    for old,new in [
        ('  const samples=[];', '''  const samples=[];
  const queueProbe={first:0,last:0,rows:[]},queuePending=new Set();
  function sampleQueue(id,stamp) {
    const ms=stamp-start;
    if (ms<%d || ms>=%d) return;
    queueProbe.first||=id;
    queueProbe.last=id;
    if (id%%%d) return;
    // Preserve issue order even if the Worker receives callbacks out of order.
    const row=[id,Math.floor(ms*1000),null];
    queueProbe.rows.push(row);
    if (queuePending.size>=%d) return;
    const task=device.queue.onSubmittedWorkDone().then(()=>{
      row[2]=Math.round((performance.now()-stamp)*1000);
    },()=>{row[2]=-1;}).finally(()=>queuePending.delete(task));
    queuePending.add(task);
  }'''%(BEGIN,END,STRIDE,CAPACITY)),
        ('    frame++;', '    frame++;\n    sampleQueue(frame,at);'),
        ('    return samples;', '''    await Promise.all(queuePending);
    samples.at(-1).queueProbe=queueProbe;
    return samples;''')]:
        require(code.count(old)==1,'unexpected queue probe hook '+old)
        code=code.replace(old,new)
    routes[SOAK]=(mime,lambda:code.encode())


def summarize(rows):
    """Join queue observations to already verified opt_soak frames.

    Delay includes outstanding queue work and Worker callback scheduling.
    It is an upper bound on the remaining queue latency, not draw time.
    """
    require(len(rows)==5 and rows[0]['frame']==0 and 'queueProbe' in rows[-1],
            'expected four opt_soak windows with queue observations')
    probe=rows[-1]['queueProbe']
    first,last=probe['first'],probe['last']
    frames=[None]
    stamps=[(0,0)]
    for prev,cur in zip(rows,rows[1:]):
        intervals=cur['frameRows']
        require(len(intervals)==cur['frame']-prev['frame']>0,'inconsistent queue window')
        # Each elapsed interval is rounded up by <1us. Reset the error
        # bound to the actual performance.now() reading at each checkpoint.
        us=prev['elapsedMs']*1000
        for i,entry in enumerate(intervals,1):
            us+=entry[0]
            frames.append(entry)
            stamps.append((us-i-1,us+1))
        require(stamps[-1][0]<=cur['elapsedMs']*1000<=stamps[-1][1],'invalid checkpoint clock')
    require(type(first) is type(last) is int and 0<first<=last<len(frames)-1 and
            stamps[first-1][0]<BEGIN*1000<=stamps[first][1] and
            stamps[last][0]<END*1000<=stamps[last+1][1],'invalid queue window boundaries')
    expected=range(first+(-first)%STRIDE,last+1,STRIDE)
    require(len(expected)==len(probe['rows']),'missing queue samples')
    joined=[]
    busy=failed=0
    delays=[]
    for expected_id,(frame,stamp,delay) in zip(expected,probe['rows']):
        require(type(frame) is int and frame==expected_id and type(stamp) is int and
                BEGIN*1000<=stamp<END*1000 and stamps[frame][0]<=stamp<=stamps[frame][1] and
                (delay is None or type(delay) is int and delay>=-1),'invalid queue sample')
        if delay is None:
            busy+=1
        elif delay==-1:
            failed+=1
        else:
            delays.append(delay/1000)
        joined.append([frame,stamp,delay,*frames[frame],frames[frame+1][0]])

    def distribution(values):
        ordered=sorted(values)
        if not ordered:
            return None
        return dict(median=median(ordered),p95=ordered[ceil(.95*len(ordered))-1],
                    p99=ordered[ceil(.99*len(ordered))-1],maximum=ordered[-1])

    return dict(first=first,last=last,beginMs=BEGIN,endMs=END,stride=STRIDE,capacity=CAPACITY,
                valid=len(delays),busy=busy,failed=failed,callbackDelayMs=distribution(delays),
                presentMs=distribution(r[0]/1000 for r in frames[first:last+1]),
                fields=['frame','stampUs','callbackDelayUs','elapsedUs','draws','waitUs','parkedUs','nextUs'],
                rows=joined)
