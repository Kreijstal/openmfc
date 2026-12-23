# rr.sh PROBE [lines] : probe with both DLLs at once, prints the differences (PROBE.r Microsoft, PROBE.o ours)
cd /tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad/pr
(python3 run.py $1.cpp ref ${T:-22} 2>&1 | grep -av "X conn" > $1.r) & (python3 run.py $1.cpp our ${T:-22} 2>&1 | grep -av "X conn" > $1.o) & wait
echo "$1: $(wc -l < $1.r) lines"; diff $1.r $1.o | cut -c1-200 | head -${2:-40}
