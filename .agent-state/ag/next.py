# next.py N : archives workspace N, takes the next batch of the queue and prepares it
import sys,json,subprocess,shutil,pathlib
A=pathlib.Path(__file__).resolve().parent; S=A.parent; n=sys.argv[1]
q=json.load(open(A/'queue.json')); B=json.load(open(S/'tr/batches.json')); W=A/n
old=q['slots'].get(n)
if old is not None:
    if old not in q['merged']: sys.exit(f'slot {n}: batch {old} is not merged yet')
    d=A/'done'/str(old); d.mkdir(parents=True,exist_ok=True)
    for x in('probes','batch.txt'):
        if (W/x).exists(): shutil.move(str(W/x),str(d/x))
if not q['queue']: q['slots'][n]=None; json.dump(q,open(A/'queue.json','w')); sys.exit('queue empty')
i=q['queue'].pop(0); q['slots'][n]=i
r=subprocess.run(['bash',str(A/'mk.sh'),n],capture_output=True,text=True); print(r.stdout[-1500:],r.stderr[-500:])
if 'NOT CLEAN' in r.stdout or 'removed' not in r.stdout: sys.exit('WORKSPACE NOT CLEAN')
(W/'batch.txt').write_text('\n'.join(B[i][1])+'\n'); json.dump(q,open(A/'queue.json','w'))
c=sum((W/'src'/f).read_text(errors='replace').count('{ REWRITE; }') for f in B[i][1])
print(f'slot {n}: batch {i} {B[i][0]}, {c} functions, {B[i][3]} lines, files:',*[f.split('/')[-1] for f in B[i][1]]); print('left in queue:',len(q['queue']))
