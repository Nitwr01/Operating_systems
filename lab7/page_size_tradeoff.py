import math

# Values used in the lecture's page-size example.
process_size = 1024 * 1024 # 1 MB, in bytes
entry_size = 8              # bytes per page-table entry
page_sizes = [512, 1024, 2048, 4096, 8192, 16384]

print("Page size | Page-table overhead | Average internal waste | Total overhead")
for page_size in page_sizes:
    page_table_overhead = process_size * entry_size / page_size
    internal_waste = page_size / 2
    total_overhead = page_table_overhead + internal_waste
    print(f"{page_size:9} | {page_table_overhead:18.0f} | {internal_waste:22.0f} | {total_overhead:14.0f}")

optimal_page_size = math.sqrt(2 * process_size * entry_size)
print(f"\nEstimated optimum page size: {optimal_page_size:.0f} bytes")
