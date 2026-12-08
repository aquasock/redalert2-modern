#!/usr/bin/env python3
# SPDX-License-Identifier: GPL-3.0-or-later
"""Give repeated definitions VC6's "select any" link semantics (pre-link step).

The exact build never links: each compile group is compared region by region,
so a group may carry its own copy of a function that another group also
defines (an out-of-line `template <>` member VC6 emitted as a COMDAT in every
unit, or a callee a source repeats so its unit compiles: "the accepted
separate copy remains authoritative"). The native game links every object, so
such names are defined more than once. This step marks every definition after
the first (in link order, i.e. the original's unit order) as a weak definition
(Mach-O N_WEAK_DEF, COFF/ELF STB_WEAK) in the object file, so the linker keeps
the first copy, as the VC6 linker keeps one COMDAT. The list is written next to
the inputs.

    python3 tools/weaken_duplicates.py --inputs gen/link_inputs.txt --report gen/duplicates.json
"""
import argparse
import json
import struct
import subprocess
from pathlib import Path

import host_tools

N_WEAK_DEF = 0x0080
LC_SYMTAB = 0x2
MH_MAGIC_64 = 0xFEEDFACF

STB_GLOBAL = 1
STB_WEAK = 2
SHT_SYMTAB = 2
SHN_UNDEF = 0


def definitions(paths):
    """{object path: [external defined names]} (nm in batches).

    The nm flags differ: Apple's nm takes -U to mean "defined only", GNU/llvm nm
    take --defined-only (and reject -U). The accepted line shapes are the same
    (three fields: address, type, name)."""
    out = {}
    apple = any(p.endswith('.o') and Path(p).read_bytes()[:4] == b'\xcf\xfa\xed\xfe' for p in paths[:1])
    nm = [host_tools.tool('nm'), '-g', '-U'] if apple else [host_tools.tool('nm'), '-g', '--defined-only']
    for batch in host_tools.batches(nm, paths, 400):
        text = subprocess.run(nm + batch, capture_output=True, text=True).stdout
        current = batch[0] if len(batch) == 1 else None
        for line in text.splitlines():
            if line.endswith(':') and line[:-1] in batch:
                current = line[:-1]
                continue
            parts = line.split()
            # Strong definitions only: a weak one (GNU nm's V/W, Mach-O's W) is not what
            # the linker would keep, so it must not displace a later strong copy.
            if current and len(parts) == 3 and parts[1] in 'TSDGBRCS':
                out.setdefault(current, []).append(parts[2])
    return out


def weaken_elf(path, names):
    """ELF (the native Linux build): set STB_WEAK on the named global definitions of
    the object's .symtab (the linker then keeps the strong copy, wherever it is)."""
    data = bytearray(Path(path).read_bytes())
    if data[:4] != b'\x7fELF' or data[4] != 2:
        return []
    shoff = struct.unpack_from('<Q', data, 0x28)[0]
    shentsize = struct.unpack_from('<H', data, 0x3A)[0]
    shnum = struct.unpack_from('<H', data, 0x3C)[0]
    symtab = strtab = None
    for i in range(shnum):
        e = shoff + shentsize * i
        if struct.unpack_from('<I', data, e + 4)[0] == SHT_SYMTAB:
            symtab = e
            link = struct.unpack_from('<I', data, e + 0x28)[0]
            strtab = shoff + shentsize * link
            break
    if symtab is None:
        return []
    symoff, symsize = struct.unpack_from('<QQ', data, symtab + 0x18)
    stroff, strsize = struct.unpack_from('<QQ', data, strtab + 0x18)
    changed = []
    for i in range(symsize // 24):
        e = symoff + 24 * i
        nameoff, info, _other, shndx = struct.unpack_from('<IBBH', data, e)
        if info >> 4 != STB_GLOBAL or shndx == SHN_UNDEF or not nameoff:
            continue
        end = data.index(0, stroff + nameoff, stroff + strsize)
        if bytes(data[stroff + nameoff:end]).decode() in names:
            data[e + 4] = (STB_WEAK << 4) | (info & 0x0F)
            changed.append(bytes(data[stroff + nameoff:end]).decode())
    if changed:
        Path(path).write_bytes(bytes(data))
    return changed


def weaken(path, names):
    data = bytearray(Path(path).read_bytes())
    if data[:4] == b'\x7fELF':
        return weaken_elf(path, names)
    if struct.unpack_from('<I', data, 0)[0] != MH_MAGIC_64:
        return []
    ncmds = struct.unpack_from('<I', data, 16)[0]
    off = 32
    changed = []
    for _ in range(ncmds):
        cmd, size = struct.unpack_from('<II', data, off)
        if cmd == LC_SYMTAB:
            symoff, nsyms, stroff, _strsize = struct.unpack_from('<IIII', data, off + 8)
            for i in range(nsyms):
                e = symoff + 16 * i
                strx, ntype, _sect, desc = struct.unpack_from('<IBBH', data, e)
                if not (ntype & 0x01) or (ntype & 0x0E) != 0x0E:   # external, defined in a section
                    continue
                end = data.index(0, stroff + strx)
                name = data[stroff + strx:end].decode()
                if name in names and not desc & N_WEAK_DEF:
                    struct.pack_into('<H', data, e + 6, desc | N_WEAK_DEF)
                    changed.append(name)
        off += size
    if changed:
        Path(path).write_bytes(bytes(data))
    return changed


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('--inputs', type=Path, required=True)
    ap.add_argument('--report', type=Path, required=True)
    args = ap.parse_args()
    paths = [p for p in args.inputs.read_text().split('\n') if p.strip() and p.endswith('.o')]
    first, repeats = {}, {}
    defs = definitions(paths)
    for p in paths:
        for name in defs.get(p, []):
            if name in first and first[name] != p:
                repeats.setdefault(p, set()).add(name)
            else:
                first.setdefault(name, p)
    rows = []
    for p, names in repeats.items():
        # Names that are already weak (inline functions, template
        # instantiations) need nothing; only strong repeats are changed.
        for n in sorted(weaken(p, names)):
            rows.append(dict(symbol=n, kept=Path(first[n]).name, weakened=Path(p).name))
    args.report.write_text(json.dumps(dict(
        about='Strong definitions repeated across recovered objects; later copies made weak (weaken_duplicates.py). '
              'A re-run after the first finds them already weak, so only a fresh build lists them.',
        count=len(rows), duplicates=rows), indent=1))
    print('weaken_duplicates: %d repeated definitions weakened' % len(rows))


if __name__ == '__main__':
    main()
