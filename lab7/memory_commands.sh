#!/bin/bash
# Lab06 Memory Management - Part A, B (Exercises 1-2)
echo "== Exercise 1: RAM, swap, page size =="
free -h
swapon --show
vmstat 1 5
getconf PAGE_SIZE

echo "== Exercise 2: process address space =="
sleep 60 &
PID=$!
echo "PID=$PID"
cat /proc/$PID/maps | head -n 15
pmap -x "$PID"
kill -TERM "$PID"
sleep 0.5
ps -p "$PID" || echo "Process $PID has exited."
