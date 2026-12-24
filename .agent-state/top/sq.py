import sys
out=[];items=[]
for l in sys.stdin:
    l=l.rstrip()
    if l.startswith(' AddItem '): items.append(l[9:]); continue
    if items:
        s=','.join(i.split()[0].strip("'")+'/'+i.split()[1] for i in items); s=s.replace('8/0,9/0,10/0,11/0,12/0,14/0,16/0,18/0,20/0,22/0,24/0,26/0,28/0,36/0,48/0,72/0','TTLIST'); print('  add',s); items=[]
    print(l[:230])
