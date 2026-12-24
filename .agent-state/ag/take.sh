# take.sh N [-again] [-keep] : merges workspace N, builds, runs its keep tests with both DLLs, checks with cl, prepares the next batch
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; N=$1; W=$S/ag/$N
case "$*" in *-again*) ;; *) python3 $S/ag/merge.py $N || exit 1;; esac
bash $S/vt/go.sh || exit 1; bad=0
for k in $W/probes/keep_*.cpp; do n=$(basename $k .cpp); n=${n#keep_}; for r in tref t; do for try in 1 2 3; do bash $S/pr/$r.sh $n > $S/ag/take.out 2>&1; if grep -aq "^exit 0" $S/ag/take.out || ! grep -aqi "passed" $S/ag/take.out; then break; fi; echo "$r $n: no exit code, again"; done; echo "$r $n: $(grep -ai "passed\|failed\|^ok\|^exit" $S/ag/take.out | head -4 | tr '\n' ' ' | cut -c1-300)"; grep -aq "^exit 0" $S/ag/take.out || bad=1; done; done
bash $S/ag/clz.sh $S/master $(cat $W/batch.txt) > $S/ag/clz.out; cat $S/ag/clz.out; grep -q "^BAD" $S/ag/clz.out && bad=1
K=$(cd $W/probes; ls keep_*.cpp | sed "s/^keep_//;s/.cpp$//"); bash $S/ag/clt.sh $K | tee $S/ag/clt.out; grep -q "^BAD" $S/ag/clt.out && bad=1
[ $bad = 1 ] && { echo "NOT TAKEN: something failed"; exit 1; }
python3 - $S $N <<'P'
import json,sys
p=sys.argv[1]+'/ag/queue.json'; q=json.load(open(p)); i=q['slots'][sys.argv[2]]
if i not in q['merged']: q['merged'].append(i)
json.dump(q,open(p,'w')); print('merged batches',len(q['merged']))
P
case "$*" in *-keep*) ;; *) python3 $S/ag/next.py $N;; esac
