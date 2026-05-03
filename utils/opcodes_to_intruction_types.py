import re
import sys
import argparse
from pathlib import Path
from collections import defaultdict


def detect_format(line):
    if re.search(r'\bimm20\b', line):
        return "U"
    if re.search(r'\bjimm20\b', line):
        return "J"
    if re.search(r'\bbimm12hi\b', line):
        return "B"
    if re.search(r'\bimm12hi\b', line) and not re.search(r'\bbimm12hi\b', line) and re.search(r'\brs2\b', line) and not re.search(r'\brd\b', line):
        return "S"
    if re.search(r'\brd\b', line) and re.search(r'\brs1\b', line) and re.search(r'\brs2\b', line) and not re.search(r'\bimm', line):
        return "R"
    if re.search(r'\bimm12\b', line) and not re.search(r'\bimm12hi\b', line):
        return "I"
    return None


def parse_opcode_file(filepath, opcode_map):
    with open(filepath, 'r') as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#'):
                continue
            # Пропускаем макросы, псевдоинструкции и импорты
            if line.startswith('$'):
                continue

            # Ищем опкод в любом поддерживаемом формате
            opcode_match = re.search(r'(?:6\.\.2|op)\s*=\s*(?:0x([0-9a-fA-F]+)|0b([01]+))', line)
            if not opcode_match:
                continue

            # Собираем 7-битный опкод
            hex_val = opcode_match.group(1)
            bin_val = opcode_match.group(2)
            if hex_val:
                opcode_val = int(hex_val, 16) << 2 | 0x3
            else:
                opcode_val = int(bin_val, 2) << 2 | 0x3

            opcode_hex = f"0x{opcode_val:02X}"
            fmt = detect_format(line)
            if not fmt: # странный формат
                continue

            mnemonic = line.split()[0]

            entry = opcode_map.setdefault(opcode_hex, {"formats": set(), "examples": []})
            entry["formats"].add(fmt)
            if len(entry["examples"]) < 4:
                entry["examples"].append(mnemonic)


def main():
    parser = argparse.ArgumentParser(description="op files parser")
    parser.add_argument("path", help="Path to extensions/ directory")
    parser.add_argument("--human_readable", help="Should script print human readable table", required=False, default=True)
    parser.add_argument("--array_mapping", help="Should script print code array", required=False, default=True)
    args = parser.parse_args()

    opcodes = {}
    for file_path in Path(args.path).rglob("*"):
        if file_path.is_file() and file_path.suffix == "":
            parse_opcode_file(file_path, opcodes)

    if args.human_readable:
        print(f"{'Opcode':<10} | {'Format':<10} | {'Examples'}")
        print("-" * 50)
        for op in sorted(opcodes.keys(), key=lambda x: int(x, 16)):
            fmts = ", ".join(sorted(opcodes[op]["formats"]))
            examples = ", ".join(opcodes[op]["examples"])
            print(f"{op:<10} | {fmts:<10} | {examples}")

    if args.array_mapping:
        print()
        for i in range(32): # 32 is number of possible opcodes
            i_as_str = f"0x{(i << 2 | 3):02X}"
            if i_as_str in opcodes:
                print(f"inst_type::{list(opcodes[i_as_str]["formats"])[0]}(),")
            else:
                print("std::nullopt,")
            if (i + 1) % 4 == 0: # just for beauty
                print()

if __name__ == "__main__":
    main()
