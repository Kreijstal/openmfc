# merge.py N : takes the finished batch of workspace N into master (working tree only)
import sys,pathlib,re,subprocess,shutil,filecmp
S=pathlib.Path(__file__).resolve().parent.parent; W=S/'ag'/sys.argv[1]; M=S/'master'; dry='-n' in sys.argv; sys.path.insert(0,str(S/'tr')); import inv
batch=(W/'batch.txt').read_text().split(); bad=0
drift=subprocess.run(['git','diff','--name-only','HEAD','--',*batch],cwd=M,capture_output=True,text=True).stdout.split()
if drift: print('changed in master meanwhile:',drift); bad=1
base=(W/'base.commit').read_text().strip() if (W/'base.commit').exists() else None
moved=subprocess.run(['git','diff','--name-only',base,'HEAD','--',*batch],cwd=M,capture_output=True,text=True).stdout.split() if base else []
if moved and '-moved' not in sys.argv: print('COMMITTED CHANGES SINCE THE WORKSPACE WAS MADE (merge by hand, then -moved):',moved); bad=1
for f in batch:
    t=(W/'src'/f).read_text(errors='replace'); n=t.count('{ REWRITE; }')
    if n: print('MISSING',n,f); bad=1
    for a,z in inv.scan(t)[1]:
        if inv.M.search(t[a:z]) and not t[a:z].startswith('// Symbol'): print('HINT',f,t.count('\n',0,a)+1,t[a:z][:120])
    a=set(re.findall(r'^// Symbol: (\S+)',(W/'base'/f).read_text(errors='replace'),re.M)); b=set(re.findall(r'^// Symbol: (\S+)',t,re.M))
    if a-b: print('LOST MARKERS',f,a-b); bad=1
other=[str(p.relative_to(W/'src')) for p in (W/'src').rglob('*') if p.is_file() and '__pycache__' not in str(p) and str(p.relative_to(W/'src')) not in batch and (not (W/'base'/p.relative_to(W/'src')).exists() or not filecmp.cmp(p,W/'base'/p.relative_to(W/'src'),False))]
print('changed outside the batch:',other)
keep=list((W/'probes').glob('keep_*.cpp')); print('tests:',[k.name for k in keep])
if bad or dry: sys.exit(bad)
for f in batch: shutil.copyfile(W/'src'/f,M/f)
for f in other:      # new headers of the batch; an existing file is never replaced
    if f.endswith('.h') and not (W/'base'/f).exists() and not (M/f).exists(): shutil.copyfile(W/'src'/f,M/f); print('new header',f)
P=M/'tests/build_ui_clients.py'; t=P.read_text()
for k in keep:
    n=k.stem[5:]; shutil.copyfile(k,M/'tests'/f'test_{n}.cpp')
    if f"'{n}'" not in t: t=t.replace("'core_classes'",f"'core_classes', '{n}'")
P.write_text(t); print('merged',len(batch),'files')
