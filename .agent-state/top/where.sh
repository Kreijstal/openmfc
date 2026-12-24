# where.sh PROBE : runs ours and names the function of the last page fault
. /tmp/sp1/env.sh
PATH=$W/../../tc/bin:$PATH lld-link @$W/link2.rsp /map:/tmp/sp1/dll.map /out:/tmp/sp1/x.dll >/dev/null 2>&1; rm -f /tmp/sp1/x.dll
python3 - "$1" <<'P'
import sys,re,subprocess,bisect,os
W=os.environ['W']; o=subprocess.run([W+'/run-probe',sys.argv[1],'our'],capture_output=True,text=True).stdout
print('\n'.join(o.split('\n')[-6:]))
b=int(re.search(r'BASE ([0-9A-Fa-f]+)',o).group(1),16)
syms=[]
for l in open('/tmp/sp1/dll.map',errors='replace'):
    m=re.match(r'\s*[0-9a-f]{4}:[0-9a-f]{8}\s+(\S+)\s+([0-9a-f]{16})\s+(?:f )?(?:i )?(\S+)?',l)
    if m: syms.append((int(m.group(2),16),m.group(1),m.group(3)))
    m=re.match(r'\s*Preferred load address is ([0-9a-f]+)',l)
    if m: pref=int(m.group(1),16)
syms.sort(); k=[s[0] for s in syms]
for a in set(re.findall(r'at address ([0-9A-F]+)|@([0-9A-F]+)',o)):
    a=int(a[0] or a[1],16)-b+pref; i=bisect.bisect(k,a)-1; print(hex(a-pref),syms[i][1:],a-syms[i][0])
P
