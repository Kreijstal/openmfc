# clz.sh SRCROOT FILE... : syntax check with Microsoft's cl (all given files, two at a time)
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; R=$1; shift; cd $R; M=$(ls -d $S/tc/msvc-dl/VC/Tools/MSVC/*); K=$(ls -d "$S/tc/msvc-dl/Windows Kits/10/Include/"*|tail -1)
export WINEPREFIX=$S/wp-cl WINEDEBUG=-all XDG_RUNTIME_DIR=/run/user/0 CL="/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH" ROOT=$R; n=0
one() { o=$($S/tc/msvc-dl/bin/x64/cl /nologo /Zs /EHs /MD /std:c++17 /W0 /DUNICODE /D_UNICODE /DNOMINMAX /D_WIN32_WINNT=0x0601 /FIwinsock2.h /FIobjbase.h /FIcommdlg.h /FIshellapi.h /I$ROOT/include /I$ROOT/phase4/src /DOPENMFC_EXPORTS $1 2>&1); if echo "$o" | grep -qi "error"; then echo "BAD $1"; echo "$o" | grep -i error | head -5 | cut -c1-240; else echo "ok $1"; fi; }
export -f one; export S; printf '%s\n' "$@" | grep '\.cpp$' | xargs -P2 -I{} bash -c 'one {}' | tee $S/clz.$$ | grep -v "^ok"; echo "checked $(grep -c '^ok\|^BAD' $S/clz.$$)"; rm -f $S/clz.$$
