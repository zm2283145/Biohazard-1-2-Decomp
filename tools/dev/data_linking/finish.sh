#!/bin/bash
# finish.sh: after move.py: strip, names, build
P=.venv/bin/python; L=../linkdata
cp $L/moved.json $L/moved_last.json; $P $L/strip.py | tail -1; $P $L/remake2.py | tail -1; $P $L/strip.py | grep -v "^src\|^lib" | tail -5; cp $L/moved_last.json $L/moved.json; $P $L/secs.py 2>&1 | tail -2 | cut -c1-200; $P $L/unify.py | tail -4; python3 $L/realnames.py; python3 $L/fix14.py; python3 $L/srcfix.py; python3 $L/dups.py; python3 $L/fnames.py
(PB=4 BUILD_JOBS=4 timeout 280 $P $L/pbm.py) > $L/b1.log 2>&1; grep -A5 FAILED $L/b1.log | cut -c1-600; grep -c "\] OK" $L/b1.log
