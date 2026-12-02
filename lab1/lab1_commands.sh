#!/bin/bash
# Lab01 - Introduction to Linux: basic commands practice
# Run: bash lab1_commands.sh
# All work is done inside ./lab1_workspace so nothing outside is touched.

set -e
BASE="$(pwd)/lab1_workspace"
rm -rf "$BASE"
mkdir -p "$BASE"
cd "$BASE"

echo "===== 1. pwd ====="
pwd
cd /tmp && pwd
cd ~ && pwd
cd "$BASE"

echo "===== 2. ls ====="
ls
ls -l
ls -la            # shows . and .. entries

echo "===== 3. cd ====="
cd /tmp
cd ..             # one level up -> /
pwd
cd ~
pwd
cd "$BASE"
cd /tmp
cd - >/dev/null   # back to previous directory
pwd

echo "===== 4. mkdir ====="
mkdir linux-course
cd linux-course
mkdir week1 week2 assignments
ls

echo "===== 5. touch ====="
cd week1
touch notes.txt commands.txt questions.txt
ls -l

echo "===== 6. cp ====="
cp notes.txt backup.txt
mkdir -p backup
cp notes.txt backup/
ls . backup

echo "===== 7. mv ====="
mv backup.txt old-notes.txt
mv old-notes.txt backup/
ls backup

echo "===== 8. rm ====="
rm backup/old-notes.txt
mkdir temp_dir && touch temp_dir/tmp.txt
rm -r temp_dir
ls

echo "===== 9. echo ====="
echo "Nijat Bayramov" > info.txt
echo "Baku Higher Oil School" >> info.txt
echo "Operating Systems" >> info.txt

echo "===== 10. cat ====="
cat info.txt
printf 'pwd\nls -la\ncd ~\nmkdir test\ntouch file.txt\n' > commands.txt
cat commands.txt

echo "===== 11. whoami ====="
whoami

echo "===== 12. hostname ====="
hostname

echo "===== 13-14. clear / history ====="
echo "'clear' only clears the screen; 'history' still shows earlier commands."
echo "(history works in an interactive shell, run it manually in the terminal)"

echo "Lab1 done. Workspace: $BASE"
