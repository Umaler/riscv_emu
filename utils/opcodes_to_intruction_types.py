#!/usr/bin/env python3
import re
import sys

def parse_opcode_file(filepath):
    opcode_map = {}

    with open(filepath, 'r') as f:
        for line in f:
            line = line.strip()
            if not line or line.startswith('#') or line.startswith('$pseudo_op'):
                continue  # Пропускаем комментарии и псевдоинструкции

            parts = line.split()
            mnemonic = parts[0]

            # Извлекаем биты 6..2 и 1..0
            hi_match = re.search(r'6\.\.2=0x([0-9a-fA-F]+)', line)
            lo_match = re.search(r'1\.\.0=3', line)

            if not hi_match and not lo_match:
                continue  # Пропускаем инструкции без явного опкода

            # Собираем 7-битный опкод: (hi << 2) | lo
            opcode_val = (int(hi_match.group(1), 16) << 2) | 0x3
            opcode_hex = f"0x{opcode_val:02X}"

            # Определяем формат по ключевым словам полей
            if re.search(r'\bimm20\b', line) and re.search(r'\brd\b', line) and not re.search(r'\brs1\b', line):
                fmt = "U"
            elif re.search(r'\bjimm20\b', line) and re.search(r'\brd\b', line):
                fmt = "J"
            elif re.search(r'\bbimm12hi\b', line) and re.search(r'\bbimm12lo\b', line):
                fmt = "B"
            elif re.search(r'\bimm12hi\b', line) and re.search(r'\bimm12lo\b', line):
                fmt = "S"
            elif re.search(r'\brd\b', line) and re.search(r'\brs1\b', line) and re.search(r'\brs2\b', line) and not re.search(r'\bimm', line):
                fmt = "R"
            else:
                fmt = "I"  # Loads, ALU-immediate, JALR, SYSTEM, FENCE

            if opcode_hex not in opcode_map:
                opcode_map[opcode_hex] = {"formats": set(), "examples": []}

            opcode_map[opcode_hex]["formats"].add(fmt)
            if len(opcode_map[opcode_hex]["examples"]) < 4:
                opcode_map[opcode_hex]["examples"].append(mnemonic)

    return opcode_map
