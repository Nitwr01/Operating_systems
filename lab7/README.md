# Lab 7 – Memory Management (page size, mmap, segmentation)

Source: `Lab_Memory_Management_Practical.pdf` – "LAB 06 – Memory Management" (Ramil Vəliyev, 14.11.2026)

Files (names from the lab): `page_count.c`, `page_size_tradeoff.py`, `mmap_file.c`, `mmap_mode_demo.c`,
`mprotect_demo.c`, `page_fault_time.py`, `compaction_demo.py`. Part A/B commands: `memory_commands.sh`.

```bash
make
bash memory_commands.sh                       # Exercises 1-2
./page_count; python3 page_size_tradeoff.py   # Exercise 3
./mmap_file                                   # Exercise 4 (in 2nd terminal: grep mapped_demo.txt /proc/PID/maps)
cat mapped_demo.txt
printf 'ORIGINAL\n' > map_mode.txt; ./mmap_mode_demo shared;  cat map_mode.txt   # SHARED!!
printf 'ORIGINAL\n' > map_mode.txt; ./mmap_mode_demo private; cat map_mode.txt   # ORIGINAL
./mprotect_demo                               # Exercise 6
python3 page_fault_time.py                    # Exercise 7
python3 compaction_demo.py                    # Exercise 8
```

## Results / answers
- **Ex.1** – page size on Codespaces is 4096 bytes (4 KB). It must be read from the system because it differs between machines/architectures (e.g. 16 KB on some ARM).
- **Ex.2** – `/proc/PID/maps` shows `r-xp` (executable code) and `rw-p` (writable data/heap/stack) regions. The process must still run, otherwise `/proc/PID` disappears. Each process has its own page table → its own virtual address space.
- **Ex.3** – 8 + 5 + 4 = 17 pages > 16 → does NOT fit. With `data_size = 12000` → 3 pages, total 15 → fits. Every area uses whole pages, so sizes are rounded up. `page_size_tradeoff.py` shows the minimum total overhead at **4096 bytes** (= √(2·1 MB·8)).
- **Ex.4** – `mmap()` maps the file into the virtual address space, `msync()` writes the changes to the file, `munmap()` removes the mapping. The file contains `This text was written through mmap().`
- **Ex.5** – `MAP_SHARED` writes go to the file (`SHARED!!`); `MAP_PRIVATE` is copy-on-write, so the file stays `ORIGINAL`.
- **Ex.6** – before `mprotect()` the page is read+write, after it read-only; reading still works, writing would cause SIGSEGV.
- **Ex.7** – 15000 faults × 2 ms = 30 s overhead, normal execution 30 s; halving faults → 45 s. With 10000 faults: overhead 20 s, normal 40 s, new 5000 faults → 10 s, new runtime 50 s. Normal execution stays the same, only the fault overhead becomes smaller.
- **Ex.8** – before compaction 8 free units but the largest hole is only 3, so a 5-unit segment cannot fit (external fragmentation). Compaction moves S0, S2, S4 together → one 8-unit hole, S5 fits.

### Challenges
1. Change the `message[]` in `mmap_file.c`; `map_size` is computed from it, so the mapping is always large enough.
2. Values that fit: text 32768 (8), data 12000 (3), stack 15870 (4) → 15 pages ≤ 16.
3. In `compaction_demo.py` use `S1 * 2` and `S3 * 4`, and 0 trailing free units → total free 6, largest hole 4 before compaction, 6 after.

### Oral questions (short)
1. Page – fixed-size block of virtual memory; pages allow non-contiguous allocation.
2. Internal fragmentation – unused space inside the last page; bigger pages → more waste.
3. Smaller pages → more pages → more page-table entries.
4. `/proc/PID/maps` – address ranges, permissions, offset, device, inode, file path.
5. Virtual address – used by the program; physical – real RAM location.
6. `getconf PAGE_SIZE` – system page size in bytes.
7–8. `mmap()` maps the file into memory; `munmap()` removes the mapping.
9. SHARED – changes go to the file and other processes; PRIVATE – copy-on-write, private.
10. `msync()` forces the changes to be written to the file.
11. `mprotect()` changes access permissions of pages.
12. Private write creates a private copy of the page (copy-on-write).
13. Segmentation – variable-size segments; freeing them leaves holes.
14. Compaction moves segments together to make one big free block.
15. Free memory is split into holes, none big enough for one contiguous block.
