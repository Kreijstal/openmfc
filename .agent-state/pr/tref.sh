# tref.sh CLIENT : test client with ref library, log rl_$1.log
cd /tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad/pr; OUT=R_$1_ref python3 run.py ../master/tests/test_$1.cpp ref ${T:-55} > rl_$1.log 2>&1; grep -av "X conn" rl_$1.log | head -${L:-20} | cut -c1-300
