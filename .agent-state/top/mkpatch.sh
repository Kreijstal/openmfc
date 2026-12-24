. /tmp/sp1/env.sh
( for f in $(cat batch.txt); do echo "$(basename $f)"; done; echo SmartDocking.h; echo '*.orig'; echo __pycache__; echo tests; echo tools; echo mfc_complete_ordinal_mapping.json ) > /tmp/sp1/excl
# relative to base/ with the results of workspace 4 (tmp/base4); apply with patch -p1 in src/
(cd tmp && ln -sfn ../src src; diff -urN -X /tmp/sp1/excl base4 src/ > external.patch; rm src); sed -i 's#^diff -urN -X /tmp/sp1/excl #diff -urN #' tmp/external.patch
grep -c '^diff' tmp/external.patch; grep '^diff' tmp/external.patch | awk '{print $NF}'
