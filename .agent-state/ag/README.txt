State of the OpenMFC rewrite, saved by ag/save.sh. To set it up on a new machine:
1. Scratchpad S; link the old path /tmp/claude-0/-home-user-openmfc/7f9baf88-242c-5d11-b3f0-13853e1c96f6/scratchpad to it. Copy ag tr vt pr and top/* (to S itself).
2. apt: wine wine64 msitools xvfb clang-20 clang-tools-20 lld-20 llvm-20. Links in S/tc/bin to /usr/lib/llvm-20/bin (clang-cl lld-link llvm-rc llvm-lib llvm-ml llvm-readobj); S/tc/bin/midl calls tc/msvc-dl/bin/x64/midl; S/wbin/clang-cl turns /I of the SDK into -imsvc.
3. msvc-wine: vsdownload.py --accept-license --with-mfc yes --dest S/tc/msvc-dl; delete atlmfc/src at once (Microsoft's sources); install.sh; vt/case.py.
4. Worktrees: S/master (branch work/msgmaps from origin/master, then git am master/*.patch, git apply master/worktree.diff), S/citree (branch ci-diagnostics = session branch).
5. wine prefixes with wineboot: wp-probe, copies wp-probe2 wp-cl wp-dr. vt/go.sh builds (first time 10 minutes).
6. ag/mk.sh N prepares workspace N for its batch.txt; copy work/N back over src and probes.
Before every push also: bash $S/libs.sh (library tests; only ole_data_source and process_local fail on this machine)
