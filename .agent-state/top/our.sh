# our.sh RUN CLIENT... : runs these tests with OUR DLL of a CI run on real Windows, with stacks of crashes (session branch)
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; R=$1; shift; exec 9>$S/citree.lock; flock 9; cd $S/citree; A=""
for c in "$@"; do A="$A --client $c"; cp $S/master/tests/test_$c.cpp tests/; python3 $S/diagh.py tests/test_$c.cpp; done; cp $S/master/tests/build_ui_clients.py tests/
sed "s/gh run download [0-9]*/gh run download $R/; s/^\( *python tests.build_ui_clients.py --build clients\).*/\1$A/" $S/pre_workflow.yml > .github/workflows/app_clients.yml
git add -A tests .github; git commit -q --allow-empty -m "Locate a crash on Windows (not for master)" && git push origin ci-diagnostics:claude/phase-4-windows-abi-q2mYB 2>&1 | tail -1; H=$(git rev-parse HEAD); flock -u 9
for i in 1 2 3 4 5 6; do sleep 10; Q=$(gh run list -R Kreijstal/openmfc --commit $H --workflow app_clients.yml --json databaseId --jq '.[0].databaseId'); [ -n "$Q" ] && break; done; gh run watch $Q --interval 20 > /dev/null 2>&1; gh run view $Q --log 2>&1 | cut -f3- | cut -c30-260 > $S/our.log; echo "run $Q"; grep -a "clients passed\|FAILED" $S/our.log | sort -u
D=$S/art$R; [ -d $D ] || gh run download $R -R Kreijstal/openmfc -n openmfc-dll -D $D
python3 - $D $S/our.log <<'P'
import sys,subprocess,re,bisect,pathlib
dll=str(next(pathlib.Path(sys.argv[1]).rglob('openmfc.dll'))); out=subprocess.run(['llvm-readobj','--coff-exports',dll],capture_output=True,text=True).stdout
ex=sorted((int(b,16),a) for a,b in re.findall(r'Name: (\S*)\s+RVA: 0x([0-9A-Fa-f]+)',out)); K=[e[0] for e in ex]
L=open(sys.argv[2],errors='replace').read().split('\n'); last=max((i for i,l in enumerate(L) if 'DIAG exception' in l),default=None)
if last is not None:
    print([l for l in L[:last] if 'DIAG line' in l][-1:]); print(L[last])
    for l in L[last+1:last+34]:
        m=re.search(r'DIAG   (\S+)\+([0-9a-f]+)',l)
        if not m: break
        x=int(m[2],16); s=''
        if m[1].lower()=='openmfc.dll': i=bisect.bisect_right(K,x)-1; s=f'{ex[i][1][:110]} +{x-ex[i][0]:x}'
        print('  ',m[1],m[2],s)
P
