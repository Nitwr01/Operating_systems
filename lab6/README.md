# Lab 6 – Virtual Address Translation Simulator

Sources: `Simplified_Virtual_Address_Translation_Lab.pdf`, `Virtual_Address_Translation_Theory.pdf` (Ramil Vəliyev, 07.11.2026)

```bash
python3 address_translation.py
```

Page size 1024 B, addresses 0–4095, page table: 0→2, 1→0, 2→3, 3→invalid.

## Test results
| Virtual address | VPN | Offset | Result |
|---|---|---|---|
| 100 | 0 | 100 | Physical address = 2148 |
| 1200 | 1 | 176 | Physical address = 176 |
| 2500 | 2 | 452 | Physical address = 3524 |
| 3500 | 3 | 428 | PAGE FAULT |
| -5 | – | – | Error: negative addresses are not allowed |
| 4096 | – | – | Error: address must be between 0 and 4095 |
| hello | – | – | Error: please enter a number or q |
| q | – | – | Exit |

## Answers
1. **Virtual address** – the address a program uses inside its own address space; it is not the real RAM location.
2. **Page table** – a map that tells for every virtual page which physical frame holds it and whether it is valid (in RAM).
3. **Virtual page vs physical frame** – a page is a fixed-size block of the virtual address space, a frame is a block of the same size in physical RAM.
4. **3500** is in page 3, whose valid bit is No (page not in RAM) → page fault.
5. A **page fault** is a legal address whose page is not in memory right now (the OS can load it); an **out-of-range address** does not belong to the address space at all and is an error.
