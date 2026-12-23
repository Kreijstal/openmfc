# quick.sh : all clients with our DLL, four groups at once; prints the number that passed and the failures
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master; export PATH=$S/tc/bin:$PATH CL=/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH XDG_RUNTIME_DIR=/run/user/0 WINEDEBUG=-all
C=($(python3 -c "import sys;sys.path.insert(0,'tests');import build_ui_clients as b;print(*b.CLIENTS)")); mkdir -p $S/q
for g in 0 1 2 3; do ( A=(); for i in "${!C[@]}"; do [ $((i%4)) = $g ] && A+=(--client ${C[$i]}); done; D=$S/q/b$g; rm -rf $D; mkdir -p $D; cp $S/dev/vt/openmfc.* $D/; [ -d $S/q/wp$g ] || cp -a $S/wp-probe $S/q/wp$g; WINEPREFIX=$S/q/wp$g python3 tests/build_ui_clients.py --build $D --sdk $S/tc/msvc-dl "${A[@]}" > $S/q/$g.log 2>&1 ) & done; wait
cat $S/q/[0-3].log | grep -a " clients passed" | awk '{p+=$1; t+=$3} END{print p" of "t" passed"}'; cat $S/q/[0-3].log | grep -a "^FAILED\|^failed\|FAIL line\|does not build\|error:" | sort -u | cut -c1-250
