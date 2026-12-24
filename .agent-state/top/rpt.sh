. /tmp/sp1/env.sh
for t in 0 1; do sed "1i #define TH $t" probes/rp4.cpp > probes/rp5.cpp; ./run-probe rp5 our > /tmp/sp1/rp5$t.our; echo "== rp4 $t"; diff <(G /tmp/sp1/rp5$t.ref|grep -v '^  *recent\|^ *sl \|^ *div') <(G /tmp/sp1/rp5$t.our|grep -v '^  *recent\|^ *sl \|^ *div')|head -${1:-40}; done
./run-probe rp1 our >/tmp/sp1/rp1.our; echo == rp1; diff <(G /tmp/sp1/rp1.ref|grep -v '^  *recent\|^ *sl ') <(G /tmp/sp1/rp1.our|grep -v '^  *recent\|^ *sl ')|head -30
