#!/usr/bin/env python3
"""Read constants and data out of WurmieMania.exe.

Ghidra used an image base of 0x800000 (Ghidra VA).  The PE itself is linked at
0x400000, so file offset = RVA(ghidra_va - 0x800000) mapped through the section
table.

Usage:
    pe.py dump  0x8c8a44 [len]
    pe.py f32   0x8948b8 [count]
    pe.py f64   0x8c8a44 [count]
    pe.py ext80 0x89f3cc [count]
    pe.py i32   0x905354 [count]
    pe.py bytes 0x92d378 [len]
    pe.py str   0x92d378 [len]
    pe.py secs

ext80 decodes the x87 80-bit extended format used for Delphi/Delphi-GLScene
long-double constants.
"""
import struct
import sys
from pathlib import Path

EXE = Path(__file__).resolve().parents[2] / "wurmiemania" / "WurmieMania.exe"
if not EXE.exists():
    EXE = Path("/home/fezjo/Games/wurmiemania/WurmieMania.exe")

GHIDRA_BASE = 0x800000

data = EXE.read_bytes()
_pe = struct.unpack_from("<I", data, 0x3C)[0]
_nsec = struct.unpack_from("<H", data, _pe + 6)[0]
_opt = _pe + 24
_sections = []
for _i in range(_nsec):
    _off = _opt + struct.unpack_from("<H", data, _pe + 20)[0] + _i * 40
    _name = data[_off : _off + 8].rstrip(b"\0").decode("ascii", "replace")
    _vsize, _vaddr, _rawsize, _rawptr = struct.unpack_from("<IIII", data, _off + 8)
    _sections.append((_name, _vaddr, _vsize, _rawptr, _rawsize))


def va_to_off(va):
    rva = va - GHIDRA_BASE
    for name, vaddr, vsize, rawptr, rawsize in _sections:
        if rawsize == 0:
            continue
        if vaddr <= rva < vaddr + min(vsize, rawsize):
            off = rawptr + (rva - vaddr)
            if off >= len(data):
                raise ValueError(f"{va:#x} is in uninitialised/bss part of {name}")
            return off, name
    raise ValueError(f"{va:#x} not mapped (ghidra va)")


def read_bytes(va, n):
    off, _ = va_to_off(va)
    return data[off : off + n]


def ext80(b):
    mant = int.from_bytes(b[:8], "little")
    se = int.from_bytes(b[8:10], "little")
    sign = -1.0 if se >> 15 else 1.0
    exp = se & 0x7FFF
    if exp == 0:
        return sign * mant * 2.0 ** (-16382 - 63)
    if exp == 0x7FFF:
        return sign * float("inf") if mant == 0 else float("nan")
    try:
        return sign * mant * 2.0 ** (exp - 16383 - 63)
    except OverflowError:
        return sign * float("inf")


def show_secs():
    print(f"image base (ghidra) {GHIDRA_BASE:#x}")
    for name, vaddr, vsize, rawptr, rawsize in _sections:
        print(
            f"{name:8s} rva {vaddr:#08x} vsize {vsize:#08x} "
            f"raw {rawptr:#08x} rawsize {rawsize:#08x}"
        )


def main():
    if len(sys.argv) < 2:
        print(__doc__)
        return 1
    cmd = sys.argv[1]
    if cmd == "secs":
        show_secs()
        return 0
    if len(sys.argv) < 3:
        print(__doc__)
        return 1
    va = int(sys.argv[2], 0)
    n = int(sys.argv[3], 0) if len(sys.argv) > 3 else 1
    if cmd == "dump":
        b = read_bytes(va, n)
        for i in range(0, len(b), 16):
            chunk = b[i : i + 16]
            hexs = " ".join(f"{x:02x}" for x in chunk)
            asc = "".join(chr(x) if 32 <= x < 127 else "." for x in chunk)
            print(f"{va + i:08x}  {hexs:<47s}  {asc}")
        return 0
    if cmd == "bytes":
        print(read_bytes(va, n).hex())
        return 0
    if cmd == "str":
        b = read_bytes(va, n)
        print(b.split(b"\0")[0].decode("latin-1"))
        return 0
    if cmd == "ext80":
        var = []
        for i in range(n):
            b = read_bytes(va + i * 10, 10)
            val = ext80(b)
            if val == 0.0 or abs(val) < 1e30:
                shown = f"{val:.17g}"
            else:
                shown = f"{val:g}"
            print(f"{va + i * 10:#x}: {shown}")
        return 0
    fmt = {"f32": "<f", "f64": "<d", "i32": "<i", "i16": "<h", "u8": "B"}[cmd]
    size = struct.calcsize(fmt)
    for i in range(n):
        b = read_bytes(va + i * size, size)
        val = struct.unpack(fmt, b)[0]
        if cmd == "f32":
            exact = f" (0x{struct.unpack('<I', b)[0]:08x})"
        elif cmd == "f64":
            exact = f" (0x{struct.unpack('<Q', b)[0]:016x})"
        else:
            exact = ""
        print(f"{va + i * size:#x}: {val!r}{exact}")
    return 0


if __name__ == "__main__":
    sys.exit(main())
