import re,bisect
r=[]
for l in open('unc.map',errors='replace'):
    k=re.match(r'\s*\d+:[0-9a-f]+\s+(\S+)\s+([0-9a-f]{16})',l)
    if k: r.append((int(k[2],16),k[1]))
r.sort()
for a in open('last.txt').read().split():
    x=int(a,16)
    if 0x140000000<=x<0x142000000: i=bisect.bisect_right(r,(x,'~'))-1; print(r[i][1][:120],hex(x-r[i][0]))
