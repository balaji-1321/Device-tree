from pyfdt.pyfdt import FdtBlobParse

DTB_FILE = "stm32f407.dtb"   # put your dtb file here

# ------------------------------
# Read and parse DTB
# ------------------------------
with open(DTB_FILE, "rb") as f:
    blob = f.read()

fdt = FdtBlobParse(blob).to_fdt()

print("\n============================")
print("  STM32 Peripherals in DTB")
print("============================\n")

# ---------------------------------
# Walk all nodes and print details
# ---------------------------------
for node in fdt.resolve_path("/").walk():

    # Skip root
    if node.path == "/":
        continue

    print(f"[NODE] {node.path}")

    # Print status
    if "status" in node:
        print(f"  status: {node['status'][0]}")

    # Print register address (reg property)
    if "reg" in node:
        reg = node["reg"]
        addr = reg[0]
        size = reg[1] if len(reg) > 1 else 0
        print(f"  reg: 0x{addr:08X}  size=0x{size:X}")

    # Print interrupts
    if "interrupts" in node:
        ints = node["interrupts"]
        print(f"  interrupts: {ints}")

    # Print compatible info
    if "compatible" in node:
        print(f"  compatible: {node['compatible'][0]}")

    print()
