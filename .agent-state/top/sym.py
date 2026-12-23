# sym.py : names the openmfc.dll+offset frames of stdin, using the public symbols of the objects through the export table and the archive
import sys,re,subprocess,bisect
S='/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad'
out=subprocess.run([S+'/tc/bin/llvm-readobj','--coff-exports',S+'/dev/vt/openmfc.dll'],capture_output=True,text=True).stdout
ex=sorted((int(b,16),a) for a,b in re.findall(r'Name: (\S*)\s+RVA: 0x([0-9A-Fa-f]+)',out)); K=[e[0] for e in ex]
for l in sys.stdin:
    m=re.search(r'openmfc\.dll\+([0-9a-f]+)',l)
    if m: x=int(m[1],16); i=bisect.bisect_right(K,x)-1; l=l.rstrip()+f'  {ex[i][1][:100]} +{x-ex[i][0]:x}\n'
    sys.stdout.write(l)
