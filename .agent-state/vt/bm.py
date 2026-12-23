# bm.py [-adopt] ... : phase4/scripts/build_msvc.py, but a changed header only recompiles the files that include it
import sys,re,hashlib,functools,json,pathlib
S=pathlib.Path('/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad').resolve(); sys.path.insert(0,str(S/'master/phase4/scripts')); sys.dont_write_bytecode=True
import build_msvc as b
R=b.ROOT; I=[R/'include',R/'phase4/src']; X=re.compile(rb'^\s*#\s*include\s*["<]([^">]+)[">]',re.M)
@functools.lru_cache(None)
def inc(p):
    d=p.read_bytes(); r=[]
    for m in X.findall(d):
        for q in [p.parent]+I:
            f=(q/m.decode()).resolve()
            if f.is_file(): r.append(f); break
    return hashlib.sha256(d).hexdigest(),r
def deps(p):
    seen={}; todo=[p.resolve()]
    while todo:
        q=todo.pop()
        if q in seen: continue
        h,r=inc(q); seen[q]=h; todo+=r
    return hashlib.sha256(repr(sorted((str(k),v) for k,v in seen.items())).encode()).hexdigest()
old=b.object_key; b.header_digest=lambda: ''; b.object_key=lambda s,c,f,h: old(s,c,f,deps(s))
if '-adopt' in sys.argv:
    out=(S/'build-vt').resolve(); f,l=b.compile_flags((S/'tc/msvc-dl').resolve(),'clang-cl'); f=[p for x in f for p in (['-imsvc',x[2:]] if x.startswith('/I') and not x[2:].startswith(str(R)) else [x])]
    for s in b.sources(): (out/'obj'/s.relative_to(R)).with_suffix('.build.json').write_text(json.dumps({'key':b.object_key(s,'clang-cl',f,'')}))
    print('adopted'); sys.exit()
sys.exit(b.main())
