# relay.sh FILE.cpp : compares the shape-drawing calls to gdi32 that both DLLs make (Wine draws some shapes alike that Windows does not)
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/pr
export XDG_RUNTIME_DIR=/run/user/0 WINEPREFIX=$S/wp-relay WINEDLLOVERRIDES='msvcp140,vcruntime140,vcruntime140_1,mfc140u=n;mscoree,mshtml='
n=$(basename $1 .cpp)
for k in ref our; do (DLL=dev/vt timeout 60 python3 run.py $1 $k > relay.$k.build 2>&1); done
cat > relay.reg <<'R'
REGEDIT4

[HKEY_CURRENT_USER\Software\Wine\Debug]
"RelayInclude"="gdi32.RoundRect;gdi32.Rectangle;gdi32.Polygon;gdi32.Polyline;gdi32.Ellipse;gdi32.LineTo;gdi32.MoveToEx;gdi32.Arc;gdi32.Pie;gdi32.CreatePen;gdi32.ExtCreatePen;gdi32.CreateRoundRectRgn"
R
WINEDEBUG=-all xvfb-run -a wine regedit relay.reg >/dev/null 2>&1; WINEPREFIX=$WINEPREFIX wineserver -w 2>/dev/null
for k in ref our; do (cd $k; WINEDEBUG=+relay timeout -s KILL 50 xvfb-run -a wine $n.exe 2>&1 | grep -a "Call gdi32\.\|^failed\|passed" | sed 's/^[0-9a-f]*://; s/ ret=.*//; s/([0-9a-f]*,/(dc,/; s/(dc,0*/(dc,/' > ../relay.$k.txt); done
wc -l relay.ref.txt relay.our.txt | head -2; for k in ref our; do echo $k; sed 's/.*gdi32\.\([A-Za-z]*\).*/\1/' relay.$k.txt | sort | uniq -c; done; diff relay.ref.txt relay.our.txt | head -${2:-40}
