"""Deduplicate the audit's address leads without turning them into export seeds."""
from collections import Counter
import csv


def candidates(report):
    groups={}
    reports={r['target']:r.get('reports',[]) for r in report['observations']}
    checks={row['target']:row['result'] for kind in ('virtualPreflight','keyPreflight')
            for row in report.get(kind,[])}

    def add(target,kind,source='',status='missing'):
        if status=='mapped':
            return
        row=groups.setdefault(target,dict(status=status,kinds=set(),sources=set()))
        row['kinds'].add(kind)
        if source:
            row['sources'].add(source)

    for row in report['observations']:
        add(row['target'],'observed',status=row['status'])
    coverage=report.get('indirectCoverage',{})
    for edge in coverage.get('edges',[]):
        add(edge['target'],'observed-indirect',edge['site'],edge['status'])
    for hint in coverage.get('hints',[]):
        add(hint['target'],hint['kind']+'-hint',hint['source'],hint['status'])
    for kind,group in report.get('totals',{}).get('commands',{}).items():
        for target in group['missing']:
            add(target,'command-'+kind)
    for row in report['direct']:
        add(row['target'],'direct',row['block'],row['status'])
    for row in report['switches']:
        for pc in row['missing']:
            add(pc,'switch',row['site'],'inside-block' if pc in row['split'] else 'missing')
    for kind in ('callbacks','resourceCallbacks','globalCallbacks'):
        for group in report[kind]:
            if kind=='callbacks' and not group['dispatch']:
                continue
            for row in group['entries']:
                add(row['target'],kind,row['site'],row['status'])
    for group in report.get('keyCallbacks',[]):
        for row in group['entries']:
            add(row['target'],'key-callback',row['site']+'@'+row['slot'],row['status'])
    for table in report['vtables']:
        for row in table['missing']:
            add(row['target'],'trace-table' if table['traceCandidate'] else 'table',
                f"{table['table']}[{row['slot']}]",row['status'])

    # A sampled word is a hint about the receiver, never proof of a call.
    # Sum once per (table, target) even if a method occurs in several slots.
    samples=Counter()
    heads=Counter()
    late={}
    for table in report.get('observedTables',[]):
        for target in {e['target'] for e in table['missing']}:
            samples[target]+=table['samples']
            heads[target]+=table['headSamples']
            late.setdefault(target,set()).update(table.get('afterCheckpoint',[]))
    result=[]
    for pc,row in groups.items():
        kinds=row['kinds']
        check=checks.get(pc,'')
        if kinds & {'observed','observed-indirect'}:
            priority='0-observed'
        elif row['status']!='missing' or check in ('conflict','review-code','inside-instruction','split-required'):
            priority='5-boundary-or-code'
        elif kinds & {'direct','switch','command-console','command-parser'}:
            priority='1-control-flow'
        elif check in ('review-rtti','review-destructor','review-havok-release') or kinds-{'trace-table','table'}:
            priority='2-structural'
        elif 'trace-table' in kinds or heads[pc] or late.get(pc):
            priority='3-trace-table'
        else:
            priority='4-table'
        result.append(dict(priority=priority,targetVA=pc,status=row['status'],preflight=check,
                           evidence=' '.join(sorted(kinds)),references=len(row['sources']),
                           headSamples=heads[pc],tableSamples=samples[pc],
                           afterCheckpoint=' '.join(sorted(late.get(pc,()))),
                           sitesOrSlots=' '.join(sorted(row['sources'])),reports=' '.join(reports.get(pc,()))))
    return sorted(result,key=lambda r:(r['priority'],-r['headSamples'],not r['afterCheckpoint'],-r['tableSamples'],
                                       -r['references'],r['targetVA']))


def write_batch(report,directory):
    def write(name,columns,rows):
        with (directory/name).open('w',newline='',encoding='utf-8') as output:
            writer=csv.DictWriter(output,fieldnames=columns.split())
            writer.writeheader()
            writer.writerows(rows)
    edges=report.get('indirectCoverage',{}).get('edges',[])
    columns='block site op operand target status hits'
    write('aot-indirect.csv',columns,edges)
    write('aot-synthetic.csv',columns,report.get('syntheticCoverage',{}).get('edges',[]))
    hits=Counter()
    targets=Counter()
    for edge in edges:
        hits[edge['site']]+=edge['hits']
        targets[edge['site']]+=1
    write('aot-indirect-sites.csv','block site op operand targets hits',
          (dict(site,targets=targets[site['site']],hits=hits[site['site']]) for site in report.get('indirect',[])))
    rows=candidates(report)
    columns='priority targetVA status preflight evidence references headSamples tableSamples afterCheckpoint sitesOrSlots reports'
    write('aot-unmapped.csv',columns,rows)
    if 'virtualLookahead' in report:
        trial=report['virtualLookahead']
        write('aot-lookahead.csv',columns+' viaVA viaSite',trial['candidates'])
        print('aot-lookahead.csv',len(trial['candidates']),'conditional candidates',
              'blocked at '+','.join(trial['blocked']) if 'blocked' in trial else '')
    imports=[dict(symbol=r['symbol'],iatRVA=r['iatRva'],sites=' '.join(r['sites']))
             for r in report['imports']['unbound'] if r['sites']]
    write('aot-unbound-imports.csv','symbol iatRVA sites',imports)
    print('aot-unmapped.csv',len(rows),dict(Counter(row['priority'] for row in rows)))
    print('aot-unbound-imports.csv',len(imports))
