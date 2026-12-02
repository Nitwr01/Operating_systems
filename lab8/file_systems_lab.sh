#!/bin/bash
# Linux Lab: File Systems (Lecture 10) - all 8 sections
# Run: bash file_systems_lab.sh
# Workspace: ~/file_system_lab

LAB=~/file_system_lab
rm -rf "$LAB"

echo "=============== 1. File and Directory Operations ==============="
mkdir "$LAB"                                              # 1
cd "$LAB"
mkdir documents images backup                             # 2
touch documents/notes.txt documents/report.pdf documents/program.c   # 3
printf "Line 1: Operating Systems\nLine 2: File Systems lab\nLine 3: Nijat Bayramov\n" > readme.txt   # 4
cat readme.txt                                            # 5
echo "Line 4: appended line" >> readme.txt                # 6
echo "Line 5: another appended line" >> readme.txt
cat readme.txt
cp readme.txt backup/                                     # 7
mv backup/readme.txt backup/readme_backup.txt             # 8
mv documents/report.pdf backup/                           # 9
rm documents/program.c                                    # 10
ls documents/program.c 2>/dev/null || echo "program.c no longer exists"

echo "=============== 2. Directory Structure and Paths ==============="
pwd                                                       # 1
ls -la "$LAB"                                             # 2
if command -v tree >/dev/null; then tree "$LAB"; else find "$LAB" | sort; fi   # 3
cd documents && pwd                                       # 4 relative
cd ../backup && pwd                                       # 5 relative
cd ~ && pwd                                               # 6
cat "$LAB/backup/readme_backup.txt"                       # 7 absolute path
mkdir "$LAB/documents/projects"                           # 8
echo "Project file" > "$LAB/documents/projects/project.txt"
cat "$LAB/documents/projects/project.txt"
rm -r "$LAB/documents/projects"                           # 9
cd "$LAB"

echo "=============== 3. File Types and Extensions ==============="
echo "plain text" > sample.txt                            # 1
printf '#include <stdio.h>\nint main(void){return 0;}\n' > sample.c
touch sample.jpg sample.zip
file sample.txt sample.c sample.jpg sample.zip            # 2
mv sample.txt sample.data                                 # 3
file sample.data
echo "-> Linux checks the content, not the extension (empty .jpg/.zip = 'empty')."   # 4

echo "=============== 4. File Attributes ==============="
ls -l                                                     # 1
ls -l readme.txt                                          # 2
stat readme.txt                                           # 3
stat documents                                            # 4 directory vs file

echo "=============== 5. Permissions ==============="
ls -l readme.txt                                          # 1
chmod 644 readme.txt                                      # 2 rw-r--r--
ls -l readme.txt                                          # 3
echo "secret" > private.txt
chmod go-rwx private.txt                                  # 4
printf '#!/bin/bash\necho "Hello from script.sh"\n' > script.sh
chmod 700 script.sh                                       # 5 rwx------
ls -l private.txt script.sh
./script.sh
chmod u-r private.txt                                     # 6 try to read without permission
cat private.txt 2>&1 || true
chmod 644 private.txt                                     # 7 restore read
cat private.txt

echo "=============== 6. Hard Links and Symbolic Links ==============="
echo "original text" > original.txt                       # 1
ln original.txt hard_link.txt                             # 2
ln -s original.txt soft_link.txt                          # 3
ls -li original.txt hard_link.txt soft_link.txt           # 4
echo "appended text" >> original.txt                      # 5
cat hard_link.txt
cat soft_link.txt
rm original.txt                                           # 6
echo "hard link:"; cat hard_link.txt
echo "soft link:"; cat soft_link.txt 2>&1 || true
rm hard_link.txt soft_link.txt                            # 7

echo "=============== 7. File Operations and Search ==============="
mkdir -p texts
for n in alpha beta gamma delta epsilon; do               # 1
    printf "file %s\nlinux file system\nline 3\nline 4\nline 5\nline 6\nline 7\nline 8\nline 9\nlast line\n" "$n" > texts/$n.txt
done
ls texts/*.txt                                            # 2
grep -n "linux" texts/*.txt                               # 3
head -n 5 texts/alpha.txt                                 # 4
tail -n 5 texts/alpha.txt                                 # 5
mv texts/epsilon.txt texts/omega.txt && ls texts          # 6
cp texts/alpha.txt images/ && ls texts/alpha.txt images/alpha.txt   # 7

echo "=============== 8. Final Practical Task ==============="
mkdir -p student/assignments student/submissions student/archive   # 1
echo "Assignment 1: processes" > student/assignments/a1.txt       # 2
echo "Assignment 2: memory"    > student/assignments/a2.txt
echo "Assignment 3: files"     > student/assignments/a3.txt
cp student/assignments/*.txt student/submissions/                 # 3
ln student/submissions/a1.txt student/submissions/a1_hard.txt     # 4
ln -s a2.txt student/submissions/a2_soft.txt
chmod 600 student/submissions/a1.txt                              # 5
chmod 644 student/submissions/a2.txt
chmod 444 student/submissions/a3.txt
if command -v tree >/dev/null; then tree student; else find student | sort; fi   # 6
ls -li student/submissions
mv student/submissions/* student/archive/                         # 7
if command -v tree >/dev/null; then tree student; else find student | sort; fi
ls -li student/archive

echo "Lab completed. Workspace: $LAB"
