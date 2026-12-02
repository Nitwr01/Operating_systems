# Lab 1 – Introduction to Linux (basic commands)

Source: `Lab01.pdf` (Ramil Vəliyev, 26.09.2026)

## Run
```bash
bash lab1_commands.sh
```
The script does every practical task (pwd, ls, cd, mkdir, touch, cp, mv, rm, echo, cat, whoami, hostname) inside `lab1_workspace/`.
`clear` and `history` should be tried manually in an interactive terminal.

## Short answers
- **OS** – system software that manages hardware (CPU, memory, storage, devices) and gives services to programs.
- **Linux** – an open-source kernel; a *distribution* (Ubuntu, Debian, Fedora…) = kernel + utilities + shell + package manager.
- **Kernel** – the core of the OS: CPU, memory, devices, file systems, networking, security.
- **Terminal vs Shell** – the terminal is the window/interface, the shell (Bash) is the program that interprets the commands.
- **Absolute vs relative path** – absolute starts from `/` (e.g. `/home/student/projects`), relative depends on the current directory (`../projects`).
- **whoami** – important because file permissions depend on which user you are.
- **hostname** – identifies the machine/server, useful when working with many remote systems.
- **clear** – only clears the screen, `history` still shows all previous commands.
