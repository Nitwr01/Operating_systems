# A small teaching simulation of segmentation and external fragmentation.
# Each list item represents one memory unit. None represents a free unit.
memory = (
    ["S0"] * 4 +
    ["S1"] * 3 +
    ["S2"] * 5 +
    ["S3"] * 2 +
    ["S4"] * 3 +
    [None] * 3
)


def show_memory(title, blocks):
    print(title)
    print(" ".join("__" if item is None else item for item in blocks))


def free_segment(blocks, segment_name):
    return [None if item == segment_name else item for item in blocks]


def largest_free_run(blocks):
    best = current = 0
    for item in blocks:
        if item is None:
            current += 1
            best = max(best, current)
        else:
            current = 0
    return best

show_memory("Initial memory:", memory)
memory = free_segment(memory, "S1")
memory = free_segment(memory, "S3")
show_memory("After freeing S1 and S3:", memory)
free_units = memory.count(None)
print(f"Total free units: {free_units}")
print(f"Largest continuous free block: {largest_free_run(memory)}")

# Compact: move allocated segments together, preserving their order.
used = [item for item in memory if item is not None]
compacted = used + [None] * (len(memory) - len(used))
show_memory("After compaction:", compacted)
print(f"Largest continuous free block after compaction: {largest_free_run(compacted)}")

# Allocate a new segment of five units after compaction.
compacted[-5:] = ["S5"] * 5
show_memory("After allocating S5 (5 units):", compacted)
