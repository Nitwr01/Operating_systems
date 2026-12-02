va_bits = int(input("Virtual address size in bits (e.g. 32): "))
ram_mb = int(input("Installed RAM in MB (power of 2, e.g. 256): "))
page_kb = int(input("Page size in KB (e.g. 4): "))

ram_bytes = ram_mb * 1024 * 1024
page_bytes = page_kb * 1024

pa_bits = ram_bytes.bit_length() - 1
offset_bits = page_bytes.bit_length() - 1

vpn_bits = va_bits - offset_bits
ppn_bits = pa_bits - offset_bits

print()
print(f"Virtual address : {va_bits} bits = {vpn_bits} (page number) + {offset_bits} (offset)")
print(f"Physical address: {pa_bits} bits = {ppn_bits} (page number) + {offset_bits} (offset)")
print(f"Page table entries needed          : {2 ** vpn_bits:,}")
print(f"Entries if we mapped every word    : {2 ** (va_bits - 2):,}")
if pa_bits > va_bits:
    print("Physical address is LARGER than virtual address!")
elif pa_bits == va_bits:
    print("Physical address is the same size as virtual address.")
else:
    print("Virtual address space is larger than RAM -> virtual memory is useful.")
