# Lab 3 – Linux Commands

Source: `Lab03_Linux_Commands.pdf` (Ramil Vəliyev, 10.10.2026)

Practice files (names from the lab): `execve.c`, `myecho.c`, `students.csv`.
All commands from sections 1–17 are in `lab3_commands.sh`.

```bash
bash lab3_commands.sh
```
For `top` / `kill` the lab uses two terminals: run `sleep 300` in Terminal 1, then `ps -aux | grep sleep` and `kill -9 PID` / `kill -2 PID` in Terminal 2.

## Answers
- **cat on a missing file** → `cat: file: No such file or directory`.
- **>** replaces the file content, **>>** appends to the end.
- **cat file1 file2** prints the files in the given order; reversing the order gives a different `combined.txt`.
- **grep** prints only matching lines (case-sensitive); no match → empty output, exit code 1.
- **pipe `|`** connects stdout of the first command to stdin of the second, so `grep` filters the output of `ls -l`.
- `cat execve.c | grep main` and `grep main execve.c` give the same result; the second is more direct.
- **grep -i** ignores case (useful when you do not know the exact case); **-n** shows line numbers.
- **top** is a live, updating view; **ps -aux** is a one-time snapshot.
- **kill -9 (SIGKILL)** cannot be caught – the process is killed immediately; **kill -2 (SIGINT)** is the same as Ctrl+C and can be handled by a program (sleep stops on it too).
- **&&** runs the second command only if the first one succeeds (exit code 0); `mkdir` on an existing directory fails, so `echo "Created"` does not run.
- **cut**: `-d` = delimiter (here `,`), `-f` = field numbers to show.
