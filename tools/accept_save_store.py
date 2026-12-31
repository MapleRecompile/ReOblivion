"""Restart a clean Chrome profile and verify the Win32 close/retry contract."""
import argparse
from tools.accept_probe import check_browser
from tools.analyze.pe import ROOT,require

PAGE=b"""<!doctype html><meta charset=utf-8><script type=module>
let result;
try {
  const {check}=await import('/tests/host/save_restart.mjs');
  result=await check();
} catch(e) { result=String(e); }
await fetch('/result',{method:'POST',body:result});
</script>"""


def check(chrome):
    routes={'/':('text/html',lambda:PAGE)}
    for name in ['tests/host/save_restart','web/vfs/save_store','web/vfs/saves','web/vfs/profile',
                 'web/vfs/readonly','web/vfs/logs','web/vfs/read_files','web/host/process']:
        path=ROOT/(name+'.mjs')
        require(path.resolve()==path and path.is_file(),'bad browser test module')
        routes['/'+name+'.mjs']=('text/javascript',path.read_bytes)
    def restart(event,_):
        require(event=='stored',event)
    event,_=check_browser(None,chrome,routes=routes,expected=None,restart=restart,timeout=30)
    require(event=='restored',event)
    print('Chrome restart, IndexedDB save readback, rename collision rollback and stale writer rejection passed')


if __name__=='__main__':
    ap=argparse.ArgumentParser(description=__doc__)
    ap.add_argument('--chrome',default='/Applications/Google Chrome.app/Contents/MacOS/Google Chrome')
    check(ap.parse_args().chrome)
