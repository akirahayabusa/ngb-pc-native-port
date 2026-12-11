"""Every XBE under the given folders: the XDK layer it gets (xdk/xdk.cpp's choice, from its D3D8 and DSOUND library builds),
whether it has the network library (XNET: net/online.cpp turns online off without it), and whether it fits the stub's
reserve with room to spare (docs/35 §7 item 3: Dead or Alive 2's program once ended 9 KB before it).

  python -I tools/check_xdk.py [--margin KB] FOLDER...

Exit status 1 if a program ends closer than the margin (default 64 KB) to the end of the reserve (loader/stub/stub.c).
"""
import os
import re
import struct
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
STUB = os.path.join(HERE, '..', 'loader', 'stub', 'stub.c')


def reserve_end():
    s = open(STUB, encoding='utf-8').read()
    size = int(re.search(r'#define XBOX_RESERVE_SIZE (0x[0-9A-Fa-f]+)u', s).group(1), 16)
    return 0x10000 + size  # linked at /BASE:0x10000, the array right after the headers: an upper bound


def read_xbe(path):
    d = open(path, 'rb').read()
    if d[:4] != b'XBEH':
        return None
    base, _, size_of_image = struct.unpack_from('<III', d, 0x104)
    nsec, sec_addr = struct.unpack_from('<II', d, 0x11C)
    nlib, lib_addr = struct.unpack_from('<II', d, 0x160)

    def cstr(va):
        o = va - base
        return d[o:d.index(b'\0', o)].decode('latin-1')
    libs = {}
    for i in range(nlib):
        o = lib_addr - base + i * 16
        name = d[o:o + 8].rstrip(b'\0').decode('latin-1')
        libs[name] = struct.unpack_from('<H', d, o + 12)[0]
    sections = [cstr(struct.unpack_from('<I', d, sec_addr - base + i * 0x38 + 0x14)[0]) for i in range(nsec)]
    return base, size_of_image, libs, sections


def layer(libs):  # xdk/xdk.cpp xdk_install
    d3d8, dsound = libs.get('D3D8', 0), libs.get('DSOUND', 0)
    out = []
    if d3d8 and d3d8 < 4361:
        out.append('oldxdk(%s)' % ('4134' if d3d8 >= 4134 else '3925'))
    elif d3d8 and d3d8 < 5000:
        out.append('x4928')
    if dsound and dsound < 4134 and (dsound <= 3936 or dsound - 3936 < 4134 - dsound):
        out.append('dsound-mask')
    return ' '.join(out) or '-'


def main():
    args = sys.argv[1:]
    margin = 64 * 1024
    if args[:1] == ['--margin']:
        margin = int(args[1]) * 1024
        args = args[2:]
    end = reserve_end()
    bad = 0
    for root in args:
        for dirpath, _, files in os.walk(root):
            for f in sorted(files):
                # dashupdate.xbe: the dashboard's update on the disc, which the port never runs
                if not f.lower().endswith('.xbe') or f.lower() == 'dashupdate.xbe':
                    continue
                p = os.path.join(dirpath, f)
                x = read_xbe(p)
                if not x:
                    continue
                base, size, libs, sections = x
                xbe_end = (base + size + 0xFFF) & ~0xFFF
                spare = end - xbe_end
                ok = spare >= margin
                bad += not ok
                d3d = 'D3D8 %u' % libs['D3D8'] if 'D3D8' in libs else 'D3D8LTCG %u' % libs.get('D3D8LTCG', 0)
                print('%-60s %-14s DSOUND %-5u %-22s %-8s ends 0x%08x, %6d KB spare%s' % (
                    os.path.relpath(p, root if len(args) == 1 else os.path.dirname(root)), d3d, libs.get('DSOUND', 0),
                    layer(libs), 'XNET' if 'XNET' in sections else 'no XNET', xbe_end, spare // 1024,
                    '' if ok else '  <- under %d KB' % (margin // 1024)))
    print('reserve ends 0x%08x (loader/stub/stub.c); %d program(s) without %d KB to spare' % (end, bad, margin // 1024))
    sys.exit(1 if bad else 0)


if __name__ == '__main__':
    main()
