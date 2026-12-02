#!/bin/bash
# Lab03 - Linux Commands practice
# Run from the lab3 folder: bash lab3_commands.sh

echo "===== 1. ls -l ====="
ls
ls -l
ls -l / | head -5

echo "===== 2. cat ====="
cat execve.c
cat myecho.c
cat no_such_file.c          # error: No such file or directory

echo "===== 3. > (replace) ====="
cat execve.c > new_file
cat new_file
cat myecho.c > my_output.txt    # file with my own name
cat my_output.txt

echo "===== 4. cat multiple files ====="
cat execve.c myecho.c > new_file
cat new_file
cat myecho.c execve.c > combined.txt
diff new_file combined.txt && echo "same" || echo "-> different order"

echo "===== 5. echo > ====="
echo "Nijat Bayramov" > new_file
cat new_file
echo "Operating Systems Lab" > new_file
cat new_file                # earlier text was replaced

echo "===== 6. echo >> ====="
echo "First line" > new_file
echo "Second line" >> new_file
echo "Nijat Bayramov" >> new_file
echo "Another line" >> new_file
echo "Another line" >> new_file
cat new_file

echo "===== 7. grep ====="
grep "include" execve.c
grep "main" myecho.c
grep "banana" execve.c || echo "(no match -> empty output, exit code 1)"
grep "args" execve.c

echo "===== 8. pipe with grep ====="
ls -l / | grep "root"
ls -l / | grep "bin"
ls -l / | grep "etc"

echo "===== 9. cat | grep ====="
cat execve.c | grep "include"
cat execve.c | grep "main"
grep "main" execve.c

echo "===== 10. grep -i ====="
cat execve.c | grep -i "FAIL"
grep -i "INCLUDE" execve.c
grep "FAIL" execve.c || echo "(case-sensitive: no match)"
grep -i "FAIL" execve.c

echo "===== 11. grep -n ====="
cat execve.c | grep -i -n "fail"
grep -n "include" execve.c
grep -n "main" execve.c

echo "===== 12-13. top / ps ====="
top -b -n 1 | head -12
ps -aux | head -5

echo "===== 14-15. kill -9 / kill -2 on own sleep process ====="
sleep 300 &
PID=$!
ps -aux | grep "[s]leep 300"
kill -9 "$PID"; sleep 0.5
ps -p "$PID" >/dev/null || echo "sleep $PID stopped with SIGKILL"
sleep 300 &
PID=$!
kill -2 "$PID"; sleep 0.5
ps -p "$PID" >/dev/null || echo "sleep $PID stopped with SIGINT"

echo "===== 16. && ====="
mkdir -p practice_dir && cd practice_dir
echo "Done" > status.txt && cat status.txt
cd ..
mkdir practice_dir && echo "Created"   # fails -> Created is NOT printed

echo "===== 17. cut ====="
cut -d ',' -f 1 students.csv
cut -d ',' -f 2 students.csv
cut -d ',' -f 1,2 students.csv
cut -d ',' -f 1,3 students.csv

# cleanup of generated files
rm -rf new_file my_output.txt combined.txt practice_dir
