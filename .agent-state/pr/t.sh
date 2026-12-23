# t.sh CLIENT : test client with our library, log t_$1.log
cd /tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad/pr; OUT=R_$1_our python3 run.py ../master/tests/test_$1.cpp our ${T:-55} > t_$1.log 2>&1; grep -av "X conn" t_$1.log | head -${L:-20} | cut -c1-300
