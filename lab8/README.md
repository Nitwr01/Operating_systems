# Lab 8 – Linux File Systems

Source: `Linux_File_Systems_Lab.pdf` (Ramil Vəliyev, 21.11.2026) – practical exercises based on Lecture 10.

```bash
bash file_systems_lab.sh
```
The script completes all 8 sections inside `~/file_system_lab` (directories `documents`, `images`, `backup`,
files `readme.txt`, `readme_backup.txt`, `private.txt`, `script.sh`, links, `student/assignments|submissions|archive`).

## Observations
- **File types** – `file` looks at the content, not the extension: `sample.c` → C source, `sample.txt`/`sample.data` → ASCII text, empty `sample.jpg`/`sample.zip` → *empty*. Renaming does not change the type.
- **Attributes** – `ls -l`/`stat` show owner, group, size, modification time, permissions; a directory has type `d` and its size is the size of its entry list.
- **Permissions** – `chmod 644 readme.txt` → `rw-r--r--`; `private.txt` → `rw-------`; `script.sh` → `rwx------`. Without read permission `cat` gives *Permission denied*.
- **Hard vs symbolic link** – the hard link has the **same inode** as `original.txt`; the symbolic link has its own inode and stores the path. After deleting `original.txt` the hard link still shows the data, the symbolic link is broken (*No such file or directory*).
- **Search** – `ls *.txt`, `grep`, `head`, `tail`, `mv`, `cp`.
- **Final task** – files copied to `submissions`, linked, given different permissions and moved to `archive`.
