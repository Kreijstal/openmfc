# ciwatch.sh SHA : waits until all CI runs of a commit are over, prints those that are not green
for i in $(seq 1 240); do Q=$(gh run list -R Kreijstal/openmfc --commit $1 --limit 40 --json databaseId,name,status,conclusion --jq '.[]|"\(.status)|\(.conclusion)|\(.databaseId)|\(.name)"' 2>/dev/null); [ -n "$Q" ] && ! echo "$Q" | grep -qv "^completed" && break; sleep 20; done
echo "$Q" | grep -v "completed|success" || echo "all $(echo "$Q" | wc -l) runs green"
