"""Measure translation of all A2 blocks without retaining code or relaxing errors."""
from collections import Counter
import hashlib
import json
import re
from types import SimpleNamespace

from tools.analyze import pe
from tools.export.fp import X87Adapter
from tools.export.probe import rows, sha


def classify(body):
    if '__builtin_trap' in body or 'recomp_unmodelled' in body:
        return 'generated-trap'
    if 'recomp_unknown' in body:
        return 'unknown-target'
    return None


def audit():
    root=pe.ROOT/'analysis'/pe.PROFILE
    path=root/'cfg.json'
    baseline=json.loads((pe.REPORT/'scale.json').read_bytes())
    pe.require(sha(path)==baseline['cfgSha256'],'stale CFG')
    image,kit,kit_root=pe.load()
    from recompcore.translate import translate_block
    engine=kit.Translator(image,set(),SimpleNamespace(eager_flags=True,x87_direct=True))
    adapter=X87Adapter(kit_root)
    exits,errors,helpers=Counter(),Counter(),Counter()
    digest=hashlib.sha256()
    total=0
    with (root/'translation-issues.jsonl').open('w') as issue_file:
        for start,run,kind,targets,_ in rows(path):
            exits[kind]+=1
            reason=message=None
            if kind=='trap':
                reason='guest-trap'
            else:
                try:
                    body='\n'.join(adapter.adapt(translate_block(kit,engine,run)))+'\n'
                    reason=classify(body)
                    if not reason:
                        helpers.update(set(re.findall(r'\b(recomp_\w+)\(',body)))
                        encoded=body.encode()
                        digest.update(encoded)
                        total+=len(encoded)
                except (kit.TranslateError,ValueError) as exc:
                    reason='translation-error'
                    message=str(exc)
            if reason:
                errors[reason]+=1
                issue_file.write(json.dumps(dict(start=start,exit=kind,site=run[-1][0],
                                                  reason=reason,detail=message),sort_keys=True)+'\n')
    pe.require(not engine.unmodelled,'implicit recovery detected')
    summary=dict(profile=pe.PROFILE,cfgSha256=baseline['cfgSha256'],examined=exits.total(),
                 generated=exits.total()-errors.total(),bodyBytes=total,bodiesSha256=digest.hexdigest(),
                 issues=errors,helpersByBlock=helpers,x87=adapter.counts,
                 issueListSha256=sha(root/'translation-issues.jsonl'))
    pe.require(summary['examined']==json.loads((pe.REPORT/'coverage.json').read_text())['blocks'],
               'incomplete audit')
    (pe.REPORT/'translation.json').write_text(json.dumps(summary,indent=2,sort_keys=True)+'\n')
    print(summary['examined'],summary['generated'],total,errors)


if __name__=='__main__':
    audit()
