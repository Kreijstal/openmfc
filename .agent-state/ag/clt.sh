# clt.sh NAME... : syntax check of tests/test_NAME.cpp with Microsoft's cl and the public MFC headers, as on the CI machines
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master/tests
export S M="$(ls -d $S/tc/msvc-dl/VC/Tools/MSVC/*)" WINEPREFIX=$S/wp-cl WINEDEBUG=-all XDG_RUNTIME_DIR=/run/user/0 CL="/D_ALLOW_COMPILER_AND_STL_VERSION_MISMATCH"
one() { o=$($S/tc/msvc-dl/bin/x64/cl /nologo /Zs /EHsc /MD /std:c++17 /W0 /DUNICODE /D_UNICODE /DNOMINMAX /D_WIN32_WINNT=0x0601 /D_AFXDLL /I$M/atlmfc/include /I. test_$1.cpp 2>&1); echo "$o" | grep -qi "error" && { echo "BAD test $1"; echo "$o" | grep -i error | head -4 | cut -c1-240; } || echo "ok test $1"; }
export -f one; printf '%s\n' "$@" | xargs -P2 -I{} bash -c 'one {}'
