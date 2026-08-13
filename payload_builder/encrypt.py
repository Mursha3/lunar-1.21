#!/usr/bin/env python3
import hashlib
import struct
import os

CHRONOS_KEY_SEED = b"ChronosPayloadKey_v1_6767"

def derive_key():
    return hashlib.sha256(CHRONOS_KEY_SEED).digest()

def encrypt_payload(payload):
    key = derive_key()
    iv = os.urandom(16)

    pad_len = 16 - (len(payload) % 16)
    payload_padded = payload + bytes([pad_len] * pad_len)

    from cryptography.hazmat.primitives.ciphers import Cipher, algorithms, modes
    cipher = Cipher(algorithms.AES(key), modes.CBC(iv))
    encryptor = cipher.encryptor()
    ciphertext = encryptor.update(payload_padded) + encryptor.finalize()

    size = struct.pack("<I", len(payload))
    return size + iv + ciphertext

if __name__ == "__main__":
    import sys
    if len(sys.argv) != 3:
        print(f"Usage: {sys.argv[0]} <input.bin> <output.bin>")
        sys.exit(1)
    with open(sys.argv[1], "rb") as f:
        payload = f.read()
    encrypted = encrypt_payload(payload)
    with open(sys.argv[2], "wb") as f:
        f.write(encrypted)
    print(f"[+] Encrypted {len(payload)} bytes -> {len(encrypted)} bytes")
