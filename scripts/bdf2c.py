#!/usr/bin/env python3

import sys

GLYPHS = 256
HEIGHT = 16

def convert(source, output):
    font = [[0 for _ in range(HEIGHT)]
            for _ in range(GLYPHS)]

    with open(source, "r", encoding="ascii") as f:
        lines = iter(f)

        for line in lines:
            if not line.startswith("STARTCHAR"):
                continue

            encoding = None
            bbox = None
            bitmap = []

            for line in lines:
                parts = line.split()
                if not parts:
                    continue

                if parts[0] == "ENCODING":
                    encoding = int(parts[1])

                elif parts[0] == "BBX":
                    bbox = tuple(map(int, parts[1:]))

                elif parts[0] == "BITMAP":
                    for _ in range(bbox[1]):
                        bitmap.append(int(next(lines).strip(), 16))

                elif parts[0] == "ENDCHAR":
                    break

            if encoding is None or not 0 <= encoding < GLYPHS:
                continue

            if bbox != (8, 16, 0, -4):
                raise ValueError(
                    f"Unexpected glyph dimensions: {bbox}"
                )

            if len(bitmap) != HEIGHT:
                raise ValueError(
                    f"Invalid bitmap for encoding: {encoding}"
                )

            font[encoding] = bitmap

    with open(output, "w", encoding="ascii") as f:
        f.write("#include <stdint.h>\n\n")
        f.write("const uint8_t font[256][16] = {\n")

        for glyph in font:
            rows = ", ".join(f"0x{row:02X}" for row in glyph)
            f.write(f"    {{ {rows} }},\n")

        f.write("};\n")

    print(f"Generated {output}")

if __name__ == "__main__":
    if len(sys.argv) != 3:
        print("Usage: bdf2c.py input.bdf output.c")
        sys.exit(1)

    convert(sys.argv[1], sys.argv[2])
