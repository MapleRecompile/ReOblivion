"""Opt-in first music task at ordinary priority on disposable music_wake routes."""
from tools.analyze.pe import require
from tools.perf import music_wake


def instrument(routes, install=music_wake.instrument, *, continuation=False):
    install(routes)

    def replace(name, changes):
        mime, read = routes[name]
        source = read().decode()
        for marker, replacement in changes:
            require(source.count(marker) == 1, 'unexpected audio deadline hook '+marker)
            source = source.replace(marker, replacement)
        routes[name] = mime, lambda: source.encode()

    # Charge the first task before posting. A read completing during dispatch
    # can reset the streak, but must never promote this already ordinary task.
    # The continuation is the same boundary used by a frame without a
    # pending read. Never retry it while the page is still outstanding.
    dispatch = ('await scheduler.yield(); noop();' if continuation else
                "await scheduler.postTask(noop,{priority:'user-visible'});")
    replace(music_wake.MEDIA, [
        ("    const task=new Controller({priority:'background'});", """    if (timers && consecutive===0 && Number.isFinite(wake.lead) && wake.lead>=5) {
      consecutive++;
      wake.armed=false;
      wake.direct=true;
      """+dispatch+"""
      return;
    }
    const task=new Controller({priority:'background'});"""),
        ('  return {park,ready,begin,finish,', '  return {park,ready,begin,finish,direct:()=>!!wake.direct,'),
        ('  service.finishWake=resume.finish;', '  service.directWake=resume.direct;\n  service.finishWake=resume.finish;')])
    label = 'musicContinuation:true,' if continuation else ''
    replace(music_wake.path_resume.SOAK, [
        ('  let wakeCount=0;', '  const musicDirect=[];\n  let wakeCount=0;'),
        ('musicWakes:musicWakes.splice(0),', label+'musicWakes:musicWakes.splice(0),musicDirect:musicDirect.splice(0),'),
        ('          musicWakes.push(', '          musicDirect.push(rt.serviceMusic.directWake());\n          musicWakes.push(')])


def summarize(samples):
    """Direct rows are unarmed and unpromoted in the original ten-column format."""
    music_wake.delays(samples)
    spans = []
    for sample in samples[1:]:
        flags = sample.get('musicDirect')
        rows = sample['musicWakes']
        require(isinstance(flags, list) and len(flags) == len(rows), 'missing direct flags')
        for flag, row in zip(flags, rows):
            _, _, lead, streak, armed, cause, _, _, _, end = row
            # The trace rounds to milliseconds after the full precision gate.
            require(type(flag) is bool and (not flag or
                    (lead is not None and lead >= 5000 and streak == 0 and not armed and cause == 'none'))
                    and (flag or lead is None or lead <= 5000 or streak != 0), 'invalid direct wake')
            if flag:
                spans.append(end)
    return dict(count=len(spans), totalUs=sum(spans), slowestUs=max(spans, default=0),
                over20ms=sum(t > 20000 for t in spans))
