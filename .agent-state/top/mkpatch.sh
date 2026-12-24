. /tmp/sp1/env.sh
( for f in $(cat batch.txt); do echo "$(basename $f)"; done; echo SmartDocking.h ) > /tmp/sp1/excl
# apply with patch -p1 in src/
diff -urN -X /tmp/sp1/excl base src > tmp/external.patch; grep -c '^diff' tmp/external.patch; grep '^diff' tmp/external.patch | awk '{print $NF}'
