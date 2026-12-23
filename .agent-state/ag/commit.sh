# commit.sh "subject" < body : hygiene checks, then a commit of the whole working tree of master
S=/tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad; cd $S/master; B=$(cat); git add -A
git diff --cached -- phase4 include tests | grep "^+" | grep -iE "\bRVA\b|retail|disassem|transcribed|%r[a-z0-9]{2}\b" | grep -v m_retail | head -5
if git diff --cached --numstat | grep -q "^-"; then echo "BINARY FILES"; git diff --cached --numstat | grep "^-"; git reset -q; exit 1; fi
printf '%s\n\n%s\n\nCo-Authored-By: Claude Opus 5.6 <noreply@anthropic.com>\nClaude-Session: https://claude.ai/code/session_01Ugzs2191jVxFt7tnWNwWUQ\n' "$1" "$B" | git commit -q -F - && git log --oneline -1 && git show --shortstat --format= HEAD
