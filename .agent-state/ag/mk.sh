# mk.sh N : fresh workspace N from the last commit of master, everything marked stripped
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; N=$1; W=$S/ag/$N
mkdir -p $W; find $W -mindepth 1 -maxdepth 1 ! -name wp ! -name batch.txt -exec rm -rf {} +; mkdir -p $W/src $W/obj $W/out $W/probes
cd $S/master; git rev-parse HEAD > $W/base.commit; git archive HEAD include phase4 tests tools/gen_weak_stubs.py mfc_complete_ordinal_mapping.json | tar x -C $W/src
cd $W/src; python3 $S/tr/inv.py $W/inv.json; A=$(python3 -c "import json;print(sum(not o['f'].endswith('.h') for o in json.load(open('$W/inv.json'))))"); B=$(python3 $S/tr/strip.py . | tail -1); python3 $S/tr/inv.py $W/inv2.json > /dev/null; C=$(python3 -c "import json;print(sum(not o['f'].endswith('.h') for o in json.load(open('$W/inv2.json'))))")
echo "marked $A removed ${B#stripped } still marked $C"; [ "$A" = "${B#stripped }" ] && [ "$C" = 0 ] || echo "NOT CLEAN"
cp -a $W/src $W/base; cp -al $S/build-vt/obj/. $W/obj/; cp $S/build-vt/openmfc.res $S/build-vt/openmfc.def $W/; [ -d $W/wp ] || cp -a $S/wp-probe $W/wp
sed -e "s#$(readlink -f $S)/build-vt/obj#$W/obj#g; s#$(readlink -f $S)/build-vt/openmfc\.\(dll\|lib\)#$W/out/openmfc.\1#g; s#$(readlink -f $S)/build-vt/#$W/#g" $S/build-vt/link.rsp > $W/link.rsp
cp $S/dev/vt/openmfc.dll $S/dev/vt/openmfc.lib $W/out/; cp $S/ag/tools/* $W/; chmod +x $W/{build,run-probe,test,todo,check-cl}; rm -f $W/inv.json $W/inv2.json
echo "$N ready"
