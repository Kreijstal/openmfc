# strip.py DIR : deletes all marked bodies and every comment that hints at the disassembly in a source tree
import sys,re,pathlib
sys.path.insert(0,str(pathlib.Path(__file__).parent)); import inv
root=pathlib.Path(sys.argv[1]); total=0
for p in sorted(list((root/'phase4').rglob('*'))+list((root/'include').rglob('*'))+list((root/'tests').rglob('*'))):
    if p.suffix not in('.cpp','.h') : continue
    t=p.read_text(errors='replace'); src='phase4/src' in str(p)
    m=inv.marked(t)[0] if src and p.suffix=='.cpp' else []
    for o in sorted(m,key=lambda o:-o['i']): t=t[:o['i']]+'{ REWRITE; }'+t[o['e']:]; total+=1
    code,com=inv.scan(t)
    # blocks of neighbouring // comments go as a whole, but the symbol markers stay
    blocks=[]; 
    for a,z in com:
        line=t.rfind('\n',0,a)+1
        if blocks and not t[blocks[-1][-1][1]:a].strip() and t.count('\n',blocks[-1][-1][1],a)<=1 and not t[line:a].strip(): blocks[-1].append((a,z))
        else: blocks.append([(a,z)])
    cut=[]
    for b in blocks:
        text=' '.join(t[a:z] for a,z in b if not t[a:z].startswith('// Symbol:'))
        if inv.M.search(text) or inv.HEAD.search(text): cut+=[(a,z) for a,z in b if not t[a:z].startswith('// Symbol:')]
    for a,z in sorted(cut,reverse=True):
        line=t.rfind('\n',0,a)+1; end=t.find('\n',z); end=len(t) if end<0 else end
        if not t[line:a].strip() and not t[z:end].strip(): t=t[:line]+t[end+1:]
        else: t=t[:a].rstrip(' ')+t[z:]
    p.write_text(t)
print('stripped',total)
