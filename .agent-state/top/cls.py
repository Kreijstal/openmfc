import sys,re
t=open(sys.argv[1],errors='replace').read().replace('\r','')
for c in sys.argv[2:]:
    for m in re.finditer(r'^(class|struct)\s[^;{]*?\b'+c+r'\b[^;{]*\{',t,re.M):
        if not re.search(r'\b'+c+r'\b',m.group(0).split(':')[0]): continue
        i=m.end();d=1
        while d: d+={'{':1,'}':-1}.get(t[i],0); i+=1
        print(re.sub(r'\n\s*\n','\n',t[m.start():i+1])); break
