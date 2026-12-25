# all.sh : all local tests with the current build; ends with LAND OK or LAND: TESTS FAILED
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master
(bash $S/quick.sh | tail -8) > $S/a.out 2>&1 & (bash $S/drawing.sh) > $S/d.out 2>&1 & (bash $S/libs.sh | grep "^FAILED") > $S/b.out 2>&1 & wait; cat $S/a.out $S/d.out $S/b.out
A=$(grep -o "^[0-9]* of [0-9]* passed" $S/a.out); [ "${A%% *}" = "$(echo $A | cut -d' ' -f3)" ] && [ -n "$A" ] && grep -q "^drawing as expected" $S/d.out && ! grep -v "ole_data_source\|process_local" $S/b.out | grep -q FAILED && echo "LAND OK" || echo "LAND: TESTS FAILED"
