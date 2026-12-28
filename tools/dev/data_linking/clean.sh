#!/bin/bash
# clean.sh: put work-link in ctl, split from empty
cd ~/Developer/outbreak-decomp/linkdata/ctl || exit 1
rsync -a --delete --exclude=.git --exclude=.venv --exclude=orig --exclude=tools/compilers --exclude=/asm --exclude=/build --exclude=/assets ../../work-link/ ./
rm -rf asm build assets
timeout 570 .venv/bin/python configure.py f1 f2 > ../ctl_conf.log 2>&1; grep -n -i "error\|clash" ../ctl_conf.log | head; tail -1 ../ctl_conf.log | cut -c1-200
