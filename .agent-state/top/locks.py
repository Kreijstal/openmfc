# locks.py : lists window and other foreign calls made while a lock_guard/scoped_lock/unique_lock is held (same block)
import re,sys,pathlib
W=re.compile(r'::(SetWindowPos|MoveWindow|ShowWindow|SetParent|DestroyWindow|SendMessage\w*|SetFocus|SetActiveWindow|RedrawWindow|UpdateWindow|DeferWindowPos|EndDeferWindowPos|SetWindowRgn|SetWindowText\w*|SetWindowLong\w*|CreateWindow\w*|SetCapture|ReleaseCapture|EnableWindow)\(|->(\w*(SetWindowPos|MoveWindow|ShowWindow|SetParent|DestroyWindow|SendMessage|RecalcLayout|AdjustLayout|AdjustDockingLayout|ShowPane|ShowTab|RemovePane|InsertTab|RemoveTab|IsVisible|IsDocked|IsTabbed|IsKindOf|EnableGripper|SetFocus))\(|Virtual<')
for f in pathlib.Path('phase4/src').rglob('*'):
    if f.suffix not in('.cpp','.h'): continue
    t=f.read_text(errors='replace').split('\n'); depth=0; held=[]
    for n,l in enumerate(t,1):
        c=re.sub(r'//.*|"(\\.|[^"\\])*"','',l)
        for ch in c:
            if ch=='{': depth+=1
            elif ch=='}':
                depth-=1; held=[h for h in held if h[0]<=depth]
        m=re.search(r'std::(lock_guard|scoped_lock|unique_lock)\b.*?\((.*)\)',c)
        if m: held.append((depth,n,m[2])); 
        elif held and W.search(c): print(f'{f}:{n}: [{held[-1][2]} since {held[-1][1]}] {l.strip()[:120]}')
        if '.unlock()' in c: held=[]
