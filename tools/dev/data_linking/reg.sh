cd ~/Developer/outbreak-decomp/linkdata/reg
one(){ cd $1; for t in region_objects us_gameplay region_only; do echo "== $t $(date +%T)"; .venv/bin/python -I tools/$t.py $1 || { echo "FAILED $t"; break; }; done; echo "end $(date +%T)"; }
for v in SLES_515.89 SLES_533.19 SLUS_207.65_v1.01 SLUS_207.65_v2.00 SLUS_209.84; do one $v > $v.log 2>&1 & done; wait
