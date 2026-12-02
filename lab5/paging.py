PAGE_SIZE = 4096                              # 4 KB -> 12 offset bits

# virtual page -> page frame (None = not in RAM, present/absent bit = 0)
page_table = {0: 2, 1: 1, 2: 6, 3: 0, 4: 4, 5: 3, 6: None, 7: None,
              8: None, 9: 5, 10: None, 11: 7, 12: None, 13: None,
              14: None, 15: None}

print("Page table (virtual page -> frame):")
for page, frame in page_table.items():
    print(f"  page {page:2} -> {'-- absent --' if frame is None else 'frame ' + str(frame)}")

while True:
    text = input("\nEnter a virtual address (or q to quit): ")
    if text == "q":
        break
    va = int(text)
    page = va >> 12                           # same as va // 4096
    offset = va & 0xFFF                       # same as va % 4096
    print(f"  VA {va} = {va:016b}")
    print(f"  virtual page = {page}, offset = {offset}")
    frame = page_table.get(page)
    if frame is None:
        print("  PAGE FAULT: page is not in RAM (OS must load it from disk)")
    else:
        pa = frame * PAGE_SIZE + offset
        print(f"  frame = {frame}  ->  PA = {frame} * 4096 + {offset} = {pa}")
        print(f"  PA in binary = {pa:016b}")
