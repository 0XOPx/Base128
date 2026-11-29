# base128lib

Zero-dependency Base128 encoding and decoding library in C11 and Python.

## Specification
- **Bit packing:** 7 bytes (56 bits) -> 8 symbols (7 bits each), ~14.3% size overhead.
- **Alphabet (128 symbols):**
  - `0..93`: ASCII `0x21` (`!`) .. `0x7E` (`~`)
  - `94..127`: Latin-1 `0xA1` (`¡`) .. `0xC2` (`Â`)
- **Padding:** `0xFF` (`ÿ`) to align blocks to 8 symbols.

## Build (C)
Using Xmake:
```sh
xmake
```
Using Make / GCC:
```sh
make
```

## CLI Usage
```sh
./base128_cli -e input.bin output.b128
./base128_cli -d output.b128 restored.bin
```

## License
WTFPL 2.0
