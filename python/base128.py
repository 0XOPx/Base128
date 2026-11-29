ALPHABET = [chr(i) for i in range(0x21, 0x7F)] + [chr(i) for i in range(0xA1, 0xC3)] # Alphabet
PAD_CHAR = chr(0xFF) # Padding Character
REV_MAP = {ch: idx for idx, ch in enumerate(ALPHABET)} # Reverse Map


# Encode Bytes Function
def encode_bytes(data: bytes) -> bytes:
    out = bytearray() # Out
    enc_table = [ord(c) for c in ALPHABET] # Encoding Table
    n = len(data) # Length of Data is n
    i = 0 # i is 0
    while i < n: # I dont remember what this does
        chunk = data[i:i + 7]
        chunk_len = len(chunk)
        val = 0
        for b in chunk:
            val = (val << 8) | b
        val <<= (7 - chunk_len) * 8

        chars_needed = (chunk_len * 8 + 6) // 7
        for shift in range(49, 49 - chars_needed * 7, -7):
            out.append(enc_table[(val >> shift) & 0x7F])

        for _ in range(chars_needed, 8):
            out.append(0xFF)
        i += 7
    return bytes(out) # Return the encoded bytes


# Decode bytes
def decode_bytes(encoded: bytes) -> bytes:
    if len(encoded) % 8 != 0:
        raise ValueError("Invalid Base128 length") # Invalid length error!
    dec_table = [0xFF] * 256 # Decimal table!
    for idx, ch in enumerate(ALPHABET): # I dont remember what this did
        dec_table[ord(ch)] = idx

    out = bytearray() # out is bytearray
    for i in range(0, len(encoded), 8):
        val = 0
        valid = 0
        seen_pad = False
        for c in range(8):
            b = encoded[i + c]
            if b == 0xFF:
                seen_pad = True
                continue
            if seen_pad or dec_table[b] == 0xFF:
                raise ValueError("Invalid Base128 character")
            val = (val << 7) | dec_table[b]
            valid += 1
        if valid < 2:
            raise ValueError("Invalid Base128 block") # Invalid Base128 Block error
        val <<= (8 - valid) * 7
        byte_count = (valid * 7) // 8
        for shift in range(48, 48 - byte_count * 8, -8):
            out.append((val >> shift) & 0xFF)
    return bytes(out) # Return the decoded bytes


def encode_str(data: bytes) -> str: # Encode String
    return encode_bytes(data).decode("latin-1")


def decode_str(encoded: str) -> bytes: # Decode String
    return decode_bytes(encoded.encode("latin-1"))


if __name__ == "__main__": # Main function
    sample = b"OXOP Base128 Python Test \x00\x7f\x80\xff" # Sample
    enc = encode_str(sample) # Encode sample
    dec = decode_str(enc) # Decode sample
    assert sample == dec # Assert sample
    print("Python Base128 PASS:", len(sample), "->", len(enc), "chars") # Show Python Base128 Pass
