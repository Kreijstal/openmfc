export W=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad/ag/1
export D=$W/src/phase4/src/featurepack/docking
export P=$W/src/phase4/src
cd $W
# cmp NAME: run both, keep outputs, show a short diff
cmpr(){ ./run-probe $1 ref > /tmp/sp1/$1.ref; ./run-probe $1 our > /tmp/sp1/$1.our; diff <(tail -n +2 /tmp/sp1/$1.ref) <(tail -n +2 /tmp/sp1/$1.our) | head -c ${2:-5000}; }
our(){ ./run-probe $1 our > /tmp/sp1/$1.our; diff <(tail -n +2 /tmp/sp1/$1.ref) <(tail -n +2 /tmp/sp1/$1.our) | head -c ${2:-5000}; }
N='s/ cls 820/ cls/;/^ *px /d;s/mk000011111/mk000000000/;/^CRASH/d'
cmpr(){ ./run-probe $1 ref > /tmp/sp1/$1.ref; our $1 $2; }
our(){ ./run-probe $1 our > /tmp/sp1/$1.our; diff <(tail -n +2 /tmp/sp1/$1.ref|sed "$N") <(tail -n +2 /tmp/sp1/$1.our|sed "$N") | head -c ${2:-4000}; }
b(){ ./build || kill -INT $$; }
F () 
{ 
    sed "$N" $1 | sed 's/A.CanFloat$/x/;/ x$/d;/GetMin/d;/Icon 0/d;/SETFOCUS/d;/msg 7/d;/G.Recalc/d;/G text/d;/Gripper/d;/AfterP/d;/BeforeP/d;/CanFloat$/d'
}
rf () 
{ 
    ./run-probe $1 ref > /tmp/sp1/$1.ref;
    ./run-probe $1 our > /tmp/sp1/$1.our;
    grep -n "CRASH\|exit\|build" /tmp/sp1/$1.ref /tmp/sp1/$1.our | head -5;
    python3 /tmp/sp1/first.py /tmp/sp1/$1.ref /tmp/sp1/$1.our
}
G(){ sed "$N" $1 | sed 's, mf[01]$,,;/^     mf /d;/^ *top ?/d;s/ ref[0-9]*$//;s/div def hidden.*/x/;s/div in hidden.*/x/' | grep -v ' x$\|^ *x$'; }
dg(){ [ "$2" = o ] || ./run-probe $1 ref > /tmp/sp1/$1.ref; ./run-probe $1 our > /tmp/sp1/$1.our; diff <(G /tmp/sp1/$1.ref) <(G /tmp/sp1/$1.our); }
H(){ sed "$N" $1 | sed 's/ rgn0(0,0,0,0)//;s/ al0$//;/div .* hidden/d;/capture/d;s/ rgn3.*//;/x80008/d;/^ *div/d'; }
