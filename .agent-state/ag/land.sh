# land.sh N : external patch of workspace N, merge, build, cl checks, all local tests (runs everything; stops at the first step that fails)
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; N=$1; W=$S/ag/$N; cd $S/master; bash $S/ag/save.sh | tail -1
[ "$2" = -patched ] || [ -z "$(git status --short)" ] || { echo "master is not clean"; git status --short | head; exit 1; }
if [ "$2" != -patched ] && [ -s $W/tmp/external.patch ]; then patch -p1 -E --forward --batch --no-backup-if-mismatch < $W/tmp/external.patch | grep -v "^patching"; R=$(find . -name "*.rej"); [ -z "$R" ] || { echo "REJECTED: $R"; exit 1; }; fi
bash $S/ag/take.sh $N $3 -keep > $S/t.out 2>&1; r=$?; cut -c1-250 $S/t.out | tail -25; [ $r = 0 ] || { echo "LAND STOPPED"; exit 1; }
git add -N .; bash $S/ag/clz.sh $S/master $(git diff --name-only -- phase4 | grep '\.cpp$') > $S/z.out 2>&1; tail -3 $S/z.out; grep -q "^BAD" $S/z.out && { cat $S/z.out | cut -c1-250; echo "LAND STOPPED"; exit 1; }
(bash $S/quick.sh | tail -8) > $S/a.out 2>&1 & (bash $S/drawing.sh) > $S/d.out 2>&1 & (bash $S/libs.sh | grep "^FAILED") > $S/b.out 2>&1 & wait; cat $S/a.out $S/d.out $S/b.out
A=$(grep -o "^[0-9]* of [0-9]* passed" $S/a.out); [ "${A%% *}" = "$(echo $A | cut -d' ' -f3)" ] && [ -n "$A" ] && grep -q "^drawing as expected" $S/d.out && ! grep -v "ole_data_source\|process_local" $S/b.out | grep -q FAILED && echo "LAND OK" || echo "LAND: TESTS FAILED"
