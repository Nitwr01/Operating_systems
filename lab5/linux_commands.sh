#!/bin/bash
# Lab 6 (Virtual Memory and Paging) - Task 7: see it on a real Linux system
echo "== Part A =="
getconf PAGESIZE
free -h
swapon --show
grep -E 'VmSize|VmRSS' /proc/self/status
ps -o pid,vsz,rss,cmd -p $$

echo "== Part B =="
python3 fork_demo.py

echo "== Part C =="
cat /proc/self/maps | head -20
