# first differing step per seed
import sys
def load(p):
    r={};k=None
    for l in open(p,errors='replace').read().split('\n')[1:]:
        if l.startswith('#####'): k=l; r[k]=[]
        elif k: r[k].append(l)
    return r
a=load(sys.argv[1]);b=load(sys.argv[2]); only=int(sys.argv[3]) if len(sys.argv)>3 else 99
import re
import difflib
def near(x,y):
    nx=list(map(int,re.findall(r'-?\d+',x)));ny=list(map(int,re.findall(r'-?\d+',y)))
    return re.sub(r'-?\d+','#',x)==re.sub(r'-?\d+','#',y) and all(abs(p-q)<=TOL for p,q in zip(nx,ny))
TOL=int(sys.argv[4]) if len(sys.argv)>4 else 0
n=0
for k in a:
    x,y=a[k],b.get(k,[])
    for i,l in enumerate(x):
        m=y[i] if i<len(y) else 'MISSING'
        if l!=m and not near(l,m):
            print(k,'step',i,'of',len(x)); 
            for q in x[max(0,i-2):i]: print('   ',q)
            print(' ref',l);print(' our',m); n+=1; break
    else: print(k,'same',len(x))
    if n>=only: break
