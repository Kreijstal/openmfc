# push.sh : pushes master's HEAD if exactly these sources passed the Windows run in full.sha
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master; H=${1:-$(git rev-parse HEAD)}; git diff --quiet $H $(cat $S/full.sha) -- phase4 include tests || { echo "SOURCES DIFFER FROM THE TESTED ONES"; git diff --stat $H $(cat $S/full.sha) -- phase4 include tests | tail -4; exit 1; }
git fetch -q origin master && git merge-base --is-ancestor origin/master $H || { echo "NOT AN ANCESTOR"; exit 1; }
git push origin $H:master 2>&1 | tail -1; git fetch -q origin master; [ "$(git rev-parse origin/master)" = $H ] && echo $H > $S/ag/pushed && echo $H > $S/ag/tested && echo pushed
