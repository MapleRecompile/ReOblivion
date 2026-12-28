"""Darwin thread-clock pilot. Only sample a worker in our own disposable child."""
import ctypes as C
import json
from pathlib import Path
from select import select
import subprocess
import sys
import threading
import time


def require(ok,message):
    if not ok:
        raise ValueError(message)


def origin_bounds(beacons,precision=0):
    """Each host timestamp lies between two worker timestamps, all in ns."""
    require(len(beacons)>=2 and precision>=0,'missing clock beacons')
    last,host=0,-1
    for a,b,c in beacons:
        require(last<=a<c and host<b,'nonmonotonic clock beacon')
        last,host=c,b
    lo=max(b-c for a,b,c in beacons)-precision
    hi=min(b-a for a,b,c in beacons)+precision
    require(0<=hi-lo<=2_000_000,'inconsistent or imprecise clocks')
    return lo,hi


def measure(samples,bounds,begin,end):
    """Compare polls strictly inside and bracketing the frame at all feasible offsets."""
    lo,hi=bounds
    require(lo<=hi and end-begin>hi-lo,'empty common interval')
    inner=[]
    before=after=None
    last=cpu=0
    for a,b,value in samples:
        require(last<=a<=b and cpu<=value,'nonmonotonic CPU samples')
        last,cpu=b,value
        if begin+hi<=a and b<=end+lo:
            inner.append((a,b,value))
        if b<=begin+lo:
            before=(a,value)
        if after is None and a>=end+hi:
            after=(b,value)
    require(len(inner)>=2 and before and after,'missing thread samples')
    span=inner[-1][0]-inner[0][1]
    delta=inner[-1][2]-inner[0][2]
    outer=after[0]-before[0]
    require(span>=.85*(end-begin) and outer<=1.15*(end-begin),'insufficient frame coverage')
    return dict(wallUs=round((end-begin)/1000),coveredUs=round(span/1000),cpuUs=round(delta/1000),
                outerUs=round(outer/1000),outerCpuUs=round((after[1]-before[1])/1000),
                polls=len(inner),largestGapUs=round(max(b[1]-a[0] for a,b in zip(inner,inner[1:]))/1000))


def _worker(decoy):
    # The child gives us the real native thread ID, never a process name.
    print(threading.get_native_id(),flush=True)
    epoch=time.monotonic_ns()
    def now():
        return time.monotonic_ns()-epoch
    def beacon():
        before=now()
        print('ping',flush=True)
        return [before,int(input()),now()]
    begin=beacon()
    frames=[]
    for busy in [True,False]*3:
        start=now()
        process=time.process_time_ns()
        cpu=time.thread_time_ns()
        if busy:
            while now()-start<43_000_000:
                pass
        else:
            decoy.set()
            time.sleep(.043)
        frames.append([busy,start,now(),time.thread_time_ns()-cpu,time.process_time_ns()-process])
    end=beacon()
    print(json.dumps([[begin,end],frames]),flush=True)


def run():
    require(sys.platform=='darwin','requires Darwin libproc')
    # SDK sys/proc_info.h, PROC_PIDTHREADID64INFO. Two uint64_t counters,
    # eight int32_t fields and a 64-byte name. Never inspect the remaining data.
    proc=C.CDLL('/usr/lib/libproc.dylib',use_errno=True).proc_pidinfo
    proc.argtypes=[C.c_int,C.c_int,C.c_uint64,C.c_void_p,C.c_int]
    buf=(C.c_uint64*14)()
    samples=[]
    with subprocess.Popen([sys.executable,'-I',str(Path(__file__).resolve()),'--child'],
                          stdin=subprocess.PIPE,stdout=subprocess.PIPE,text=True) as child:
        tid=int(child.stdout.readline())
        def poll():
            require(child.poll() is None,'lost test worker')
            a=time.monotonic_ns()
            size=proc(child.pid,15,tid,buf,C.sizeof(buf))
            b=time.monotonic_ns()
            if size!=C.sizeof(buf):
                raise OSError(C.get_errno(),'child thread counter unavailable')
            samples.append((a,b,buf[0]+buf[1]))
        def reply(final=False):
            require(child.stdout.readline().strip()=='ping','missing worker beacon')
            stamp=time.monotonic_ns()
            if final:
                poll()
            print(stamp,file=child.stdin,flush=True)
        poll()
        reply()
        deadline=time.monotonic()+5
        while not select([child.stdout],[],[],.001)[0]:
            require(time.monotonic()<deadline,'worker timeout')
            poll()
        reply(final=True)
        beacons,frames=json.loads(child.stdout.readline())
        require(child.wait(timeout=3)==0 and len(frames)==6,'test child failed')
    bounds=origin_bounds(beacons)
    result=[]
    for busy,start,end,cpu,process in frames:
        row=measure(samples,bounds,start,end)
        row.update(phase='busy' if busy else 'sleep',selfUs=round(cpu/1000),processUs=round(process/1000))
        # Counters can update in batches, so an interior delta can lag
        # even after subtracting boundary time. Test the paired observations.
        require(row['cpuUs']-1000<=row['selfUs']<=row['outerCpuUs']+1000,
                'thread counter disagrees with worker clock')
        require(row['cpuUs']>20000 if busy else row['cpuUs']<3000 and row['processUs']>10000,
                'inconclusive busy/sleep trial')
        result.append(row)
    return dict(offsetWidthUs=round((bounds[1]-bounds[0])/1000),frames=result)


if __name__=='__main__':
    if sys.argv[1:]==['--child']:
        decoy=threading.Event()
        worker=threading.Thread(target=_worker,args=(decoy,))
        worker.start()
        # Negative control: this process is busy while the target sleeps.
        while worker.is_alive():
            if decoy.wait(.01):
                decoy.clear()
                until=time.monotonic_ns()+22_000_000
                while time.monotonic_ns()<until:
                    pass
        worker.join()
    elif len(sys.argv)==1:
        print(json.dumps(run(),indent=2))
    else:
        raise SystemExit('usage: python -m tools.perf.worker_time')
