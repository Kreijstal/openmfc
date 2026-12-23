# inv.py OUT.json : (in a source tree) lists all functions whose comments, or the head of their file, tie them to the disassembly
import re,sys,json,pathlib
M=re.compile(r"\bRVAs?\b|\bretail\b|disas|decompil|transcri|\bvftable\b|\bvslot|\bthunk at 0x|%[re][a-z0-9]{2}\b|\b[re](?:cx|dx|ax|bx|si|di|sp|bp)\b|\br(?:8|9|1[0-5])d?\b|\b0x1800?[0-9a-f]{5,6}\b|\b0x[1-5]?[0-9a-f]{5}\b|\bslot (?:0x)?\d+.*\+0x|vtable (?:slot|byte|offset)|vtbl ?\+|\breal MFC\b",re.I)
HEAD=re.compile(r"(?:every|all|each)\b[^.]{0,120}(?:transcri|disas|retail|RVA)|(?:transcri|disas)[^.]{0,80}(?:every|all)\b",re.I|re.S)
def scan(t):
    """tokens: comments blanked in `code`, list of comments (start,end)"""
    code=list(t); com=[]; i=0; n=len(t)
    while i<n:
        c=t[i]
        if c=='/' and t[i+1:i+2]=='/':
            j=t.find('\n',i); j=n if j<0 else j
            while t[j-1:j]=='\\' and j<n: j=t.find('\n',j+1); j=n if j<0 else j
            com.append((i,j)); code[i:j]=' '*(j-i); i=j
        elif c=='/' and t[i+1:i+2]=='*':
            j=t.find('*/',i+2); j=n if j<0 else j+2; com.append((i,j)); code[i:j]=[x if x=='\n' else ' ' for x in t[i:j]]; i=j
        elif c=='"' :
            if i and t[i-1]=='R' and not (i>1 and (t[i-2].isalnum() or t[i-2]=='_') and t[i-2] not in 'Lu8U'):
                k=t.index('(',i); e=')'+t[i+1:k]+'"'; j=t.index(e,k)+len(e)
            else:
                j=i+1
                while j<n and t[j]!='"': j+=2 if t[j]=='\\' else 1
                j+=1
            for k in range(i,min(j,n)):
                if code[k]!='\n': code[k]='s'
            i=j
        elif c=="'" and not (i and (t[i-1].isalnum())and t[i-1] not in 'Lu'):
            j=i+1
            while j<n and t[j]!="'": j+=2 if t[j]=='\\' else 1
            j+=1
            for k in range(i,min(j,n)): code[k]='s'
            i=j
        elif c=='#' and not t[t.rfind('\n',0,i)+1:i].strip():
            j=i
            while True:
                j=t.find('\n',j); 
                if j<0: j=n; break
                if t[j-1]!='\\': break
                j+=1
            for k in range(i,j):
                if code[k]!='\n': code[k]='#'
            i=j
        else: i+=1
    return ''.join(code),com
def functions(t):
    code,com=scan(t); out=[]; i=0; n=len(t); start=0; stack=[]
    while i<n:
        c=code[i]
        if c==';': start=i+1
        elif c=='#':
            j=code.find('\n',i); j=n if j<0 else j
            if not code[start:i].strip(' \n#'): pass
            i=j; continue
        elif c=='{':
            h=re.sub(r'#+',' ',code[start:i]); s=h.strip()
            isc=re.search(r'\b(?:namespace|class|struct|union|enum)\b[^()=;]*$',s) or s=='extern s' or re.fullmatch(r'extern\s+s+',s) or s.startswith('namespace') 
            # closing brace
            d=0; j=i
            while j<n:
                if code[j]=='{': d+=1
                elif code[j]=='}':
                    d-=1
                    if not d: break
                j+=1
            if isc and not re.search(r'\benum\b',s): stack.append(j); start=i+1; i+=1; continue
            if re.search(r'\)\s*(?:const|noexcept|override|final|mutable|->[^{]*|\s)*$',s) or re.search(r'\)\s*:\s*[\w:<>]+\s*[\({].*$',s,re.S) :
                # start of the declaration with its comments
                b=start
                while b<i and t[b] in ' \n\t': b+=1
                out.append((b,i,j+1)); start=j+1
            elif not re.search(r'=\s*$|=\s*[\w:]*$',s) and not s.endswith(('=',',')): pass
            i=j
            if out and out[-1][2]==j+1: i=j+1; start=j+1; continue
        elif c=='}': start=i+1
        i+=1
    return out,com,code
def name(t,code,b,i):
    s=re.sub(r'#+',' ',code[b:i]); m=re.search(r'([~\w:]+)\s*\(',s); return m[1] if m else '?'
def marked(t):
    fs,com,code=functions(t); r=[]
    first=min((f[0] for f in fs),default=0); head=''.join(t[a:b]+'\n' for a,b in com if b<=len(t) and t.count('\n',0,a)<60 and not code[:a].replace('#','').strip())
    whole=HEAD.search(re.sub(r'\n\s*//',' ',head)) if head else None
    for b,i,e in fs:
        # comments before the function: since the last code line, whole paragraph blocks included
        why=''
        for a,z in com:
            if a>=b and z<=e and M.search(re.sub(r'^// Symbol:.*','',t[a:z])): why=t[a:z]; break
        if not why and whole and t.count('\n',i,e)>=4: why='HEAD '+whole[0][:80]
        if why: r.append(dict(fn=name(t,code,b,i),b=b,i=i,e=e,why=why.replace('\n',' ')[:160]))
    return r,fs
if __name__=='__main__':
    R=[]
    for p in sorted(pathlib.Path('phase4/src').rglob('*')):
        if p.suffix not in('.cpp','.h'): continue
        t=p.read_text(errors='replace'); m,fs=marked(t)
        for o in m: o['f']=str(p); o['lines']=t.count('\n',o['i'],o['e'])+1; R.append(o)
    json.dump(R,open(sys.argv[1],'w')); print('functions',len(R),'files',len({o['f'] for o in R}))
