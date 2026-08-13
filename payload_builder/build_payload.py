#!/usr/bin/env python3
import struct
import sys
from pathlib import Path

def main():
    project_root = Path(__file__).parent.parent

    dll_path = project_root / "build" / "internal" / "chronos_module.dll"
    if not dll_path.exists():
        print(f"[!] chronos_module.dll not found at {dll_path}")
        sys.exit(1)

    with open(dll_path, "rb") as f:
        dll_data = f.read()

    # Verify PE
    assert dll_data[:2] == b'MZ', "Not a valid PE file"
    e_lfanew = struct.unpack_from("<I", dll_data, 0x3C)[0]
    assert dll_data[e_lfanew:e_lfanew+4] == b'PE\x00\x00', "Invalid PE signature"

    entry_rva = struct.unpack_from("<I", dll_data, e_lfanew + 4 + 20 + 16)[0]
    image_size = struct.unpack_from("<I", dll_data, e_lfanew + 4 + 20 + 56)[0]
    image_base = struct.unpack_from("<Q", dll_data, e_lfanew + 4 + 20 + 24)[0]

    print(f"[*] DLL: {dll_path} ({len(dll_data)} bytes)")
    print(f"[*] ImageBase: {image_base:#x}  SizeOfImage: {image_size:#x}  Entry RVA: {entry_rva:#x}")

    # Encrypt full DLL binary
    from encrypt import encrypt_payload
    encrypted = encrypt_payload(dll_data)
    print(f"[+] Encrypted: {len(encrypted)} bytes")

    output_path = project_root / "launcher" / "resources" / "payload.bin"
    with open(output_path, "wb") as f:
        f.write(encrypted)
    print(f"[+] Written to: {output_path}")

if __name__ == "__main__":
    main()
