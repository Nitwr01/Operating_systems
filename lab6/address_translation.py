"""
Operating Systems - Lab Assignment: Virtual Address Translation Simulator

Page size            : 1024 bytes
Virtual address space: 4096 bytes (0-4095) -> 4 virtual pages
Physical memory      : 4096 bytes          -> 4 frames
"""

PAGE_SIZE = 1024
ADDRESS_SPACE = 4096

# virtual page -> (physical frame, valid bit)
page_table = {
    0: {"frame": 2, "valid": True},
    1: {"frame": 0, "valid": True},
    2: {"frame": 3, "valid": True},
    3: {"frame": None, "valid": False},
}


def translate(address):
    """Return (vpn, offset, frame, physical_address); frame/PA are None on a page fault."""
    vpn = address // PAGE_SIZE
    offset = address % PAGE_SIZE
    entry = page_table.get(vpn)
    if entry is None or not entry["valid"]:
        return vpn, offset, None, None
    frame = entry["frame"]
    return vpn, offset, frame, frame * PAGE_SIZE + offset


def main():
    print("Virtual Address Translation Simulator")
    print(f"Page size = {PAGE_SIZE} bytes, valid addresses 0-{ADDRESS_SPACE - 1}")
    while True:
        user_input = input("\nEnter virtual address (q to quit): ").strip()

        if user_input.lower() == "q":
            print("Exiting program...")
            break

        try:
            address = int(user_input)
        except ValueError:
            print("Error: please enter a number or q.")
            continue

        if address < 0:
            print("Error: negative addresses are not allowed.")
            continue
        if address >= ADDRESS_SPACE:
            print(f"Error: address must be between 0 and {ADDRESS_SPACE - 1}.")
            continue

        vpn, offset, frame, physical = translate(address)
        print(f"VPN    = {address} // {PAGE_SIZE} = {vpn}")
        print(f"Offset = {address} % {PAGE_SIZE} = {offset}")
        if frame is None:
            print(f"PAGE FAULT: virtual page {vpn} is not in RAM (valid = No)")
        else:
            print(f"Physical frame   = {frame}")
            print(f"Physical address = ({frame} x {PAGE_SIZE}) + {offset} = {physical}")


if __name__ == "__main__":
    main()
