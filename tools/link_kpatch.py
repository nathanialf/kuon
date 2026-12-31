"""mkpatch.py <name> <out.h> <link address> <data align> <obj>...
Links ee-gcc objects at one address (every .text, then .rodata/.data aligned, then .bss) and writes the image as a C array."""
import sys, struct
from elftools.elf.elffile import ELFFile
name, out, link, al = sys.argv[1], sys.argv[2], int(sys.argv[3], 0), int(sys.argv[4], 0)
O = []
for o in sys.argv[5:]:
    e = ELFFile(open(o, 'rb')); O.append((list(e.iter_sections()), list(e.get_section_by_name('.symtab').iter_symbols())))
up = lambda v, a: (v + a - 1) // a * a
buf = bytearray(); lay = {}; indata = False
for n in ('.text', '.rodata', '.data'):
    for k, (S, Y) in enumerate(O):
        for i, s in enumerate(S):
            if s.name == n and s['sh_size']:
                if n != '.text' and not indata: buf += bytes(up(len(buf), al) - len(buf)); indata = True
                buf += bytes(up(len(buf), s['sh_addralign']) - len(buf)); lay[k, i] = link + len(buf); buf += s.data()
end = link + len(buf)
for k, (S, Y) in enumerate(O):
    for i, s in enumerate(S):
        if s.name == '.bss' and s['sh_size']: end = up(end, s['sh_addralign']); lay[k, i] = end; end += s['sh_size']
G = {y.name: lay[k, y['st_shndx']] + y['st_value'] for k, (S, Y) in enumerate(O) for y in Y
     if y['st_info']['bind'] == 'STB_GLOBAL' and (k, y['st_shndx']) in lay}
sx = lambda v: (v & 0xffff) - ((v & 0x8000) << 1)
for k, (S, Y) in enumerate(O):
    for s in S:
        if s['sh_type'] != 'SHT_REL' or (k, s['sh_info']) not in lay: continue
        base = lay[k, s['sh_info']] - link; hi = []
        for r in s.iter_relocations():
            y = Y[r['r_info_sym']]; p = base + r['r_offset']; w, = struct.unpack_from('<I', buf, p); t = r['r_info_type']
            v = lay[k, y['st_shndx']] + y['st_value'] if isinstance(y['st_shndx'], int) else G[y.name]
            if t == 2: w = (w + v) & 0xffffffff
            elif t == 4: w = (w & 0xfc000000) | ((w + (v >> 2)) & 0x3ffffff)
            elif t == 5: hi.append((p, w, v)); continue
            elif t == 6:
                for q, h, hv in hi: struct.pack_into('<I', buf, q, (h & 0xffff0000) | (((((h & 0xffff) << 16) + sx(w) + hv + 0x8000) >> 16) & 0xffff))
                hi = []; w = (w & 0xffff0000) | ((sx(w) + v) & 0xffff)
            else: raise SystemExit(f'relocation type {t}')
            struct.pack_into('<I', buf, p, w)
W = struct.unpack('<%dI' % (len(buf) // 4), buf)
open(out, 'w').write('/* written by the build; not tracked */\nstatic unsigned int %s[%d] = {\n' % (name, len(W)) + ''.join('    0x%08X,\n' % w for w in W) + '};\n')
