# case.py : links for every spelling with which the SDK headers include each other (Windows ignores case)
import pathlib,re,os
S=pathlib.Path('/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad'); M=next((S/'tc/msvc-dl/VC/Tools/MSVC').iterdir()); K=next((S/'tc/msvc-dl/Windows Kits/10/Include').iterdir())
D=[M/'atlmfc/include',M/'include']+[K/x for x in('ucrt','um','shared','winrt')if (K/x).exists()]
L=[M/'atlmfc/lib/x64',M/'lib/x64',next((S/'tc/msvc-dl/Windows Kits/10/Lib').iterdir())/'um/x64']
idx={}; names=set(); n=0
for d in D:
    for f in d.iterdir():
        if f.is_file(): idx.setdefault(f.name.lower(),[]).append(f)
for d in D[:2]+D[2:]:
    for f in d.iterdir():
        if f.is_file() and not f.is_symlink() and f.suffix.lower() in('.h','.inl','.rc',''):
            names.update(m.split('/')[-1] for m in re.findall(r'^\s*#\s*include\s*[<"]([^>"]+)[>"]',f.read_text(errors='replace'),re.M))
for f in list(pathlib.Path(S/'master/tests').glob('*.[ch]*'))+list((S/'master/phase4').rglob('*.[ch]*')): names.update(re.findall(r'^\s*#\s*include\s*<([^>/]+)>',f.read_text(errors='replace'),re.M))
names|=set(idx)
for x in names:
    for f in idx.get(x.lower(),[])[:]:
        p=f.parent/x
        if not p.exists(): os.symlink(f.name if not f.is_symlink() else os.readlink(f),p); n+=1
for d in L:
    for f in list(d.iterdir()):
        for x in(f.name.lower(),):
            if not (d/x).exists(): os.symlink(f.name,d/x); n+=1
print('links',n)
