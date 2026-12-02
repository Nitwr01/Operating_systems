# Lab 5 – Virtual Memory and Paging

Source: `Lab 6 Virtual Memory and Paging.pdf` (Ramil Vəliyev, 31.10.2026)

Programs (names from the lab): `bits.py`, `holes.py`, `isolation.py`, `lookup.py`, `paging.py`, `bits_split.py`, `fork_demo.py`.
Task 7 commands: `linux_commands.sh`.

```bash
python3 bits.py
python3 holes.py
python3 isolation.py
python3 lookup.py
python3 paging.py
python3 bits_split.py
bash linux_commands.sh
```

## Task 1 – address space
| Bits | RAM (GB) | Number of addresses | Size in GB | RAM big enough? |
|---|---|---|---|---|
| 16 | 1 | 65,536 | 0.00006 | Yes |
| 32 | 1 | 4,294,967,296 | 4 | No |
| 32 | 4 | 4,294,967,296 | 4 | Yes |

1. Without virtual memory, touching address 3 GB with 1 GB RAM crashes – no physical address exists.
2. 2⁶⁴ addresses ≈ 17 billion GB; no machine has that much RAM.

## Task 2 – holes (fragmentation)
1. Part A: 2 GB free, but split into two 1 GB holes (`['free','P2','P2','free']`), so P3 (2 GB, contiguous) fails.
2. Part B: P3 is in slots 0 and 3 (`['P3','P2','P2','P3']`) – not continuous, but works with paging.
3. **External fragmentation**. With P3 = 1 GB it starts in Part A because one hole is enough.

## Task 3 – isolation
1. Program 1 reads 80210000 – wrong, data corrupted.
2. Real RAM addresses 1 and 5.
3. Both maps point to RAM address 9, so they share data.
4. No – the OS can map the same physical page into both programs on purpose.

## Task 4 – lookup
1. VA 1024 → PA 2, VA 512 → PA 12.
2. First access of VA 786: data on disk, copied to RAM address 4 and map updated; second access reads PA 4 directly.
3. The first access is slower (disk is much slower than RAM).
4. VA 1536 has no entry → crash (segmentation fault).

## Task 5 – paging with 4 KB pages
| VA | Page | Offset | Frame | PA |
|---|---|---|---|---|
| 4 | 0 | 4 | 2 | 8196 |
| 4100 | 1 | 4 | 1 | 4100 |
| 8196 | 2 | 4 | 6 | 24580 |
| 20000 | 4 | 3616 | 4 | 20000 |
| 24576 | 6 | 0 | – | PAGE FAULT |
| 40000 | 9 | 3136 | 5 | 23616 |
| 45056 | 11 | 0 | 7 | 28672 |
| 65535 | 15 | 4095 | – | PAGE FAULT |

1. 24576 and 65535 fault – the OS loads the page from disk into a free frame and updates the page table.
2. VA 8196 = `0010 000000000100`, PA 24580 = `0110 000000000100`: only the top 4 bits (page → frame) change; the low 12 offset bits stay.
3. Page and frame have the same size, so the position inside the page does not change.
4. Here page 0 maps to frame 2, so VA 4 → 8196 (the lecture used another table). The answer depends on the page table.

## Task 6 – bits
| Virtual bits | RAM | Page | VPN bits | Offset | PA bits | PPN bits | Entries |
|---|---|---|---|---|---|---|---|
| 32 | 256 MB | 4 KB | 20 | 12 | 28 | 16 | 1,048,576 |
| 32 | 8 GB | 4 KB | 20 | 12 | 33 | 21 | 1,048,576 |
| 32 | 1 GB | 16 KB | 18 | 14 | 30 | 16 | 262,144 |

1. Yes, 20 / 12 / 28 / 16.
2. Physical (33 bits) > virtual (32 bits) – matches the lecture.
3. 2³⁰ / 2²⁰ = **1024 times** fewer entries.
4. Bigger pages → less flexible use of RAM and more internal waste.

## Task 7
- PAGESIZE = 4096. VSZ (virtual) is much bigger than RSS (in RAM): only part of the virtual memory is really in RAM.
- `fork_demo.py`: same address of `x` in parent and child, but values 100 vs 999 – the same virtual address maps to different physical pages → **isolation** (Task 3).
- `/proc/self/maps` addresses like `0x7ff…` are far larger than the RAM size because they are virtual.

**Why do we need virtual memory?** Each process gets its own **page table**, which gives **isolation**, removes external **fragmentation**, and lets the OS keep pages on **disk** while the **offset** inside a page stays unchanged.
