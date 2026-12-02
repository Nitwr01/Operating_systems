page_table = {512: 12, 786: "disk", 1024: 2}    # VA -> PA (or "disk")
free_frames = [4, 7, 9]                          # free places in RAM


def load(va):
    print(f"ld VA {va}")
    pa = page_table.get(va)
    if pa is None:
        print("    -> no entry in the map: CRASH (segmentation fault)\n")
        return
    if pa == "disk":
        pa = free_frames.pop(0)
        print(f"    -> data is on disk, OS copies it to RAM address {pa}")
        print("    -> OS updates the map")
        page_table[va] = pa
    print(f"    -> reads RAM address (PA) {pa}\n")


for va in [1024, 512, 786, 786, 1536]:
    load(va)
print("Final map:", page_table)
