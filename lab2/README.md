# Lab 2 – Linux System Calls

Source: `Lab02.pdf` (Ramil Vəliyev, 03.10.2026)

One C file per system call: `fork.c`, `waitpid.c`, `execve.c`, `fork_execve.c`, `exit.c`, `open.c`, `close.c`,
`read.c`, `write.c`, `lseek.c`, `stat.c`, `mkdir.c`, `rmdir.c`, `link.c`, `unlink.c`, `mount.c`, `umount.c`,
`chdir.c`, `chmod.c`, `kill.c`, `time.c`. The practical-task changes are already applied in the code (see comments).

## Build & run
```bash
make            # compiles every .c file
./fork
./waitpid
./exit; echo $?
./write && cat student.txt
./lseek 0; ./lseek 5; ./lseek 10
./stat && ls -l student.txt
./link && ls -li student.txt student_copy.txt
make clean
```

## Answers
1. **fork()** – after a successful fork there are two processes (parent + child copy). Both continue after `fork()`, so a `printf` right after it prints **twice**. Child gets `0`, parent gets the child PID.
2. **waitpid()** – the parent waits so it can collect the child's exit status and print its message after the child. Without `waitpid()` the parent can finish first and the order changes.
3. **execve()** – replaces the current program image; nothing after a successful `execve()` runs. With `fork()+execve()` only the child is replaced.
4. **exit()** – `echo $?` shows the exit status (3). `return 3` from `main` gives the same result.
5. **open()** – returns a file descriptor: a small integer index into the process' open-file table (0,1,2 are already stdin/stdout/stderr, so usually 3).
6. **close()** – second `close()` fails with *Bad file descriptor*. Files must be closed to free descriptors and flush resources.
7. **read()** – the buffer is memory where read bytes are stored; with size 10 only 9 bytes are read (1 byte for `'\0'`).
8. **write()** – returns the number of bytes written, equal to `strlen(message)`.
9. **lseek()** – the file position is where the next read/write happens. Offset 0 → `XXXA BBBB CCCC`, 5 → `AAAA XXXB CCCC`, 10 → `AAAA BBBB XXXC`.
10. **stat()** – `st_size` is the file size, same as in `ls -l`.
11. **mkdir()** – second run fails: *File exists*.
12. **rmdir()** – fails on a non-empty directory: *Directory not empty*.
13. **link()** – hard link points to the same inode (same number in `ls -li`), changes are visible through both names; a copy would be a separate inode.
14. **unlink()** – removes only a name; the data stays while another link exists.
15–16. **mount()/umount()** – attach/detach a file system to a mount point (privileged). `findmnt` shows current mounts. Unmount first so cached data is written and nothing is using it.
17. **chdir()** – changes the directory of the running process only, not of the terminal (the shell is a different process).
18. **chmod()** – `0600` = `rw-------`, `0644` = `rw-r--r--`. r = read, w = write, x = execute.
19. **kill()** – sends a signal (e.g. SIGTERM) to a process by PID; signals are used to stop/notify processes.
20. **time()** – seconds since 1970-01-01; difference of two values measures elapsed time.
