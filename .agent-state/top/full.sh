# full.sh : builds the working tree of master on the session branch and runs all clients there on real Windows with both DLLs, before the push to master
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master
cp $(git rev-parse --git-path index) $S/full.index; export GIT_INDEX_FILE=$S/full.index; git add -A . ; T=$(git write-tree); rm -f $GIT_INDEX_FILE; unset GIT_INDEX_FILE
exec 9>$S/citree.lock; flock 9; cd $S/citree; git read-tree --reset -u $T; git checkout -q HEAD -- .agent-state 2>/dev/null; for f in .github/workflows/*; do case $f in */build_openmfc.yml|*/app_clients.yml) ;; *) git rm -qf $f;; esac; done
git commit -q --allow-empty -m "Try the next step on Windows (not for master)" && git push origin ci-diagnostics:claude/phase-4-windows-abi-q2mYB 2>&1 | tail -1; H=$(git rev-parse HEAD); echo $T > $S/full.tree; flock -u 9
for i in $(seq 1 12); do sleep 10; Q=$(gh run list --commit $H --workflow app_clients.yml --json databaseId --jq '.[0].databaseId'); [ -n "$Q" ] && break; done; echo "run $Q"; gh run watch $Q --interval 30 > /dev/null 2>&1
gh run view $Q --json jobs,conclusion --jq '.conclusion, (.jobs[]|.name+" "+.conclusion)'; gh run view $Q --log-failed 2>&1 | grep -aE "FAILED|ailed line|FAIL line|clients passed" | cut -f1,3- | cut -c1-280 | sort -u | head -20; echo "full done"
