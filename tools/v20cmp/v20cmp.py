#!/usr/bin/env python3
"""v20cmp - compare Borland-compiled MFME units with the machine code of v20.1.

  v20cmp.py build [unit.cpp ...]     compile units (all annotated ones by default)
  v20cmp.py report [unit.cpp ...]    one line per function, worst first
  v20cmp.py audit [unit.cpp ...]     facts that do not depend on the optimiser:
                                     parameters on the stack, calls, offsets
  v20cmp.py diff <function|address>  side by side listing of one function
  v20cmp.py dis <address>            disassemble v20.1 with known names

A function is paired with v20.1 through the "// <address>" line that follows
its closing brace in the source. Sources are compiled in a copy (work
directory), the repository is never written to.

Environment:
  V20_IMAGE   unpacked v20.1 executable, or a flat image loaded at 0x400000
  V20_WORK    work directory
  V20_BCC     Windows path of the compiler's root directory
  V20_FLAGS   code generation flags
  V20_INC     extra include directories, separated by ;
"""
import os, re, sys, struct, bisect, subprocess, shutil, difflib, collections
from concurrent.futures import ThreadPoolExecutor
import capstone
from capstone import x86

REPO = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
CACHE = os.environ.get('XDG_CACHE_HOME', os.path.expanduser('~/.cache'))
WORK = os.environ.get('V20_WORK', os.path.join(CACHE, 'v20cmp10'))
IMAGE = os.environ.get('V20_IMAGE', '/run/media/stoned/schrott/MFME/v20/MFME_20.1_unpacked.exe')
BCC = os.environ.get('V20_BCC', r'C:\Program Files (x86)\Embarcadero\Studio\19.0')
FLAGS = os.environ.get('V20_FLAGS', '-O2 -r -pr -a4 -6 -b -k- -Vx -Ve -X- -y- -v- -vi').split()
INC = os.environ.get('V20_INC', '')
BASE = 0x400000
BCB5 = 'cbuilder5' in BCC.lower()
CDIR = 'compat5' if BCB5 else 'compat10'
COMPAT = os.path.join(os.path.dirname(os.path.abspath(__file__)), CDIR)
SYSINC = [BCC + r'\include', BCC + r'\include\vcl'] if BCB5 else [BCC + r'\include' + x for x in
          ('', r'\dinkumware', r'\windows\crtl', r'\windows\rtl', r'\windows\vcl', r'\windows\sdk')]
SRC, OBJ = os.path.join(WORK, 'src'), os.path.join(WORK, 'obj')


# ---------------------------------------------------------------- v20.1 image
class Image:
    def __init__(self, path):
        d = open(path, 'rb').read()
        pe = struct.unpack_from('<I', d, 60)[0]
        n, = struct.unpack_from('<H', d, pe + 6)
        o = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
        S = [struct.unpack_from('<4I', d, o + 40 * i + 8) + (d[o + 40 * i:o + 40 * i + 8].rstrip(b'\0'),) for i in range(n)]
        flat = len(d) >= max(va + 1 for _, va, _, _, _ in S if va) and path.endswith('.bin')
        m = bytearray(max(va + max(vs, rs) for vs, va, rs, _, _ in S))
        if flat:
            m[:len(d)] = d
        else:
            for vs, va, rs, rp, _ in S:
                m[va:va + rs] = d[rp:rp + rs]
        self.m = bytes(m)
        self.text = next((va, va + vs) for vs, va, _, _, nm in S if nm == b'.text')
        self.rel = set()
        va, size = struct.unpack_from('<II', d, pe + 24 + 96 + 5 * 8)
        # ASPack redirects the directory entry, so prefer the section itself
        for vs, sva, rs, _, nm in S:
            if nm == b'.reloc':
                va, size = sva, rs
        p = va
        while p + 8 <= va + size:
            page, bs = struct.unpack_from('<II', self.m, p)
            if bs < 8:
                break
            for w in struct.unpack_from('<%dH' % ((bs - 8) // 2), self.m, p + 8):
                if w >> 12 == 3:
                    self.rel.add(BASE + page + (w & 0xfff))
            p += bs

    def get(self, a, n):
        return self.m[a - BASE:a - BASE + n]


# ---------------------------------------------------------------- OMF objects
class Func:
    __slots__ = ('name', 'seg', 'off', 'code', 'fix')


def read_obj(path):
    """functions of an OMF object in file order; fix = {offset: (kind, symbol, addend)}"""
    d = open(path, 'rb').read()
    lnames, segs, exts, grps = [''], [None], [''], [None]
    data, fixes = {}, {}
    pubs = []
    vseg = {}               # virtual segments, index 0x4000 + external
    cur = None
    thr = {}
    p = 0

    def idx(b, q):
        return (((b[q] & 0x7f) << 8) | b[q + 1], q + 2) if b[q] & 0x80 else (b[q], q + 1)

    while p + 3 <= len(d):
        t, n = d[p], struct.unpack_from('<H', d, p + 1)[0]
        b = d[p + 3:p + 3 + n - 1]
        p += 3 + n
        w = 4 if t & 1 else 2
        rd = lambda q: int.from_bytes(b[q:q + w], 'little')
        T = t & 0xfe
        if T in (0x96, 0xca):
            q = 0
            while q < len(b):
                lnames.append(b[q + 1:q + 1 + b[q]].decode('latin1')); q += 1 + b[q]
        elif T == 0x98:
            q = 1 + (3 if b[0] >> 5 == 0 else 0)
            size = rd(q); q += w
            nm, q = idx(b, q); cl, q = idx(b, q)
            segs.append((lnames[nm], lnames[cl], size))
        elif T == 0x9a:
            nm, _ = idx(b, 0); grps.append(lnames[nm])
        elif T in (0x8c, 0xb4):
            q = 0
            while q < len(b):
                l = b[q]; exts.append(b[q + 1:q + 1 + l].decode('latin1')); _, q = idx(b, q + 1 + l)
        elif T == 0xb0:
            q = 0
            while q < len(b):
                l = b[q]; exts.append(b[q + 1:q + 1 + l].decode('latin1')); _, q = idx(b, q + 1 + l)
                k = b[q]; q += 1
                if k < 0x60:            # Borland: k = segment the definition belongs to
                    vseg[len(exts) - 1] = k
                for _ in range(2 if k == 0x61 else 1):
                    c = b[q]; q += 1 + {0x81: 2, 0x84: 3, 0x88: 4}.get(c, 0)
        elif T in (0x90, 0xb6):
            g, q = idx(b, 0); s, q = idx(b, q)
            if s == 0:
                q += 2
            while q < len(b):
                l = b[q]; nm = b[q + 1:q + 1 + l].decode('latin1'); q += 1 + l
                off = rd(q); q += w
                _, q = idx(b, q); pubs.append((s, off, nm))
        elif T == 0xa0:
            s, q = idx(b, 0); off = rd(q); q += w
            seg = data.setdefault(s, bytearray())
            if len(seg) < off + len(b) - q:
                seg.extend(bytes(off + len(b) - q - len(seg)))
            seg[off:off + len(b) - q] = b[q:]
            cur = (s, off)
        elif T == 0xa2:
            cur = None
        elif T == 0x9c and cur:
            q = 0
            while q < len(b):
                c = b[q]
                if not c & 0x80:                       # thread
                    q += 1; m = (c >> 2) & 7; key = ('F' if c & 0x40 else 'T', c & 3); v = 0
                    if not (c & 0x40 and m >= 4):
                        v, q = idx(b, q)
                    thr[key] = (m, v); continue
                off = ((c & 3) << 8) | b[q + 1]; selfrel = not c & 0x40; loc = (c >> 2) & 15; q += 2
                f = b[q]; q += 1
                if f & 0x80:
                    pass
                elif (f >> 4) & 7 < 4:
                    _, q = idx(b, q)
                if f & 8:
                    m, v = thr.get(('T', f & 3), (2, 0)); m &= 3
                else:
                    m = f & 3; v, q = idx(b, q)
                disp = 0
                if not f & 4:
                    disp = rd(q); q += w
                s, bo = cur
                fixes.setdefault(s, {})[bo + off] = (selfrel, loc, m, v, disp)
    names = collections.defaultdict(dict)
    for s, off, nm in pubs:
        names[s].setdefault(off, nm)

    def target(m, v, disp, at, s):
        add = struct.unpack_from('<i', bytes(data[s]) + b'\0\0\0\0', at)[0] + disp
        if m == 2:
            return exts[v] if v < len(exts) else '?', add
        if m == 0 and v & 0x4000:
            return exts[v & 0x3fff], add
        if m == 0:
            nm = names[v].get(add) if v in names else None
            return (nm, 0) if nm else ('%s' % segs[v][0], add)
        return '?', add
    out = []
    for s in sorted(data):
        if s & 0x4000:
            names[s] = {0: exts[s & 0x3fff]}
        if segs[vseg.get(s & 0x3fff, 1) if s & 0x4000 else s][1] != 'CODE':
            continue
        o = sorted(names[s]) or [0]
        end = len(data[s])
        for i, a in enumerate(o):
            e = o[i + 1] if i + 1 < len(o) else end
            f = Func(); f.name = names[s].get(a, '?'); f.seg = s; f.off = a; f.code = bytes(data[s][a:e])
            f.fix = {}
            for k, (sr, loc, m, v, disp) in fixes.get(s, {}).items():
                if a <= k < e:
                    f.fix[k - a] = (sr,) + target(m, v, disp, k, s)
            out.append(f)
    return out


# ---------------------------------------------------------------- sources
def rd_src(path):
    return open(path, encoding='latin1').read().replace('\r', '')


DEF = re.compile(r'^(?![ \t#/}{])[^;=\n]*?((?:\w+::)*(?:~?\w+|operator\s*\S+?))\s*\(', re.M)


def annotated(path):
    """[(name, address)] of function definitions followed by an address line"""
    r, name = [], None
    lines = rd_src(path).split('\n')
    for i, l in enumerate(lines):
        m = DEF.match(l)
        if m:
            name = m[1]
        elif l.startswith('}'):
            for k in lines[i:i + 2]:
                a = re.match(r'^\}?\s*//\s*([0-9a-f]{6})\b', k)
                if a and name:
                    r.append((name, int(a[1], 16))); name = None
                    break
    return r


def omf_key(n):
    """class and method of a mangled name, comparable with the source spelling"""
    m = re.match(r'^@?(.*?)(\$[qxw].*)?$', n)
    if n.startswith('@'):
        base = re.split(r'\$(?!b)', n[1:])[0] if '$b' in n else n[1:].split('$')[0]
        p = [x for x in base.split('@')]
        if len(p) > 1 and p[-1].startswith('$bctr'):
            p[-1] = p[-2]
        elif len(p) > 1 and p[-1].startswith('$bdtr'):
            p[-1] = '~' + p[-2]
        return '::'.join(p[-2:])
    return n.lstrip('_')


def units(args):
    if args:
        return [os.path.relpath(os.path.abspath(os.path.join(REPO, a)), REPO) for a in args]
    r = []
    for d in ('.', 'mc68000', 'Z80', 'TMS', 'COMPONENTS'):
        q = os.path.join(REPO, d)
        for f in sorted(os.listdir(q) if os.path.isdir(q) else []):
            if f.lower().endswith('.cpp') and annotated(os.path.join(q, f)):
                r.append(os.path.normpath(os.path.join(d, f)))
    return r


def objname(u):
    return re.sub(r'\.cpp$', '', u, flags=re.I).replace('/', '_').lower() + '.obj'


def sync():
    """refresh the source copy; unchanged files keep their time"""
    os.makedirs(SRC, exist_ok=True); os.makedirs(OBJ, exist_ok=True)
    ls = subprocess.run(['git', '-C', REPO, 'ls-files', '-co', '--exclude-standard'], capture_output=True, text=True).stdout.split('\n')
    for d in ('gr32', 'ECL', 'Zieglersoft', 'DT32SRC', 'cjw', 'CRC'):
        for r, _, fs in os.walk(os.path.join(REPO, d)):
            ls += [os.path.relpath(os.path.join(r, f), REPO) for f in fs if f.lower().endswith('.hpp')]
    known = set(ls)
    for d in ('', 'mc68000', 'Z80', 'TMS', 'COMPONENTS'):  # sources removed from the repository
        q = os.path.join(SRC, d)
        for f in os.listdir(q) if os.path.isdir(q) else []:
            if f.lower().endswith(('.cpp', '.h')) and os.path.join(d, f) not in known:
                os.remove(os.path.join(q, f))
    for f in ls:
        if not re.search(r'\.(cpp|c|h|hpp|inc|dfm|res)$', f, re.I) or f.startswith('tools/'):
            continue
        s, t = os.path.join(REPO, f), os.path.join(SRC, f)
        if not os.path.exists(s):
            continue
        b = open(s, 'rb').read()
        if not f.lower().endswith(('.dfm', '.res')):
            if f.lower().endswith('.h'):
                b = re.sub(rb'(?<![:\w])TPoint\b', b'Windows::TPoint' if BCB5 else b'System::Types::TPoint', b)
            if not BCB5 and f.lower().endswith('.hpp'):
                # component headers generated by the Delphi compiler of C++Builder 5
                b = re.sub(rb'\bWindows::T(Rect|Point|Size)\b', rb'System::Types::T\1', b)
                b = re.sub(rb'\bGraphics::', b'Vcl::Graphics::', b)
            b = b.replace(b'\r', b'').replace(b'\n', b'\r\n')
        if os.path.exists(t) and open(t, 'rb').read() == b:
            continue
        os.makedirs(os.path.dirname(t), exist_ok=True)
        open(t, 'wb').write(b)


    os.makedirs(os.path.join(SRC, CDIR), exist_ok=True)
    for f in os.listdir(COMPAT):
        shutil.copy(os.path.join(COMPAT, f), os.path.join(SRC, CDIR, f))


def compile1(u):
    o = os.path.join(OBJ, objname(u))
    if os.path.exists(o):
        os.remove(o)
    inc = ';'.join([CDIR] + ['.', 'mc68000', 'Z80', 'TMS', 'COMPONENTS'] + ([INC] if INC else []) +
                   SYSINC + ['cjw', 'Zieglersoft', 'gr32', 'DT32SRC', r'ECL\Source', 'CRC'])
    cmd = ['wine', BCC + r'\Bin\bcc32.exe', '-c', '-tWM', '-g0', '-w-'] + FLAGS + ['-I' + inc, '-o..\\obj\\' + objname(u), u.replace('/', '\\')]
    try:
        p = subprocess.run(cmd, cwd=SRC, capture_output=True, timeout=120, env=dict(os.environ, WINEDEBUG='-all'))
        log = p.stdout.decode('latin1').replace('\r', '')
    except subprocess.TimeoutExpired:
        log = 'Error: compiler timeout'
    open(o + '.log', 'w').write(log)
    e = [x for x in log.split('\n') if re.match(r'(Error|Fatal)', x)]
    return u, e if e or os.path.exists(o) else ['Error: no object written: ' + log[-200:]]


def build(us):
    sync()
    bad = 0
    with ThreadPoolExecutor(max(1, (os.cpu_count() or 4) - 2)) as ex:
        for u, e in ex.map(compile1, us):
            if e:
                bad += 1
                print('FAIL %-22s %d errors; %s' % (u, len(e), e[0][:150]))
    print('%d of %d units compiled' % (len(us) - bad, len(us)))


# ---------------------------------------------------------------- comparison
MD = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); MD.detail = True
Ins = collections.namedtuple('Ins', 'adr text key shape consts sym')
FAMILY = {}
for k, v in {'eax': 'ax ah al', 'ebx': 'bx bh bl', 'ecx': 'cx ch cl', 'edx': 'dx dh dl', 'esi': 'si', 'edi': 'di'}.items():
    for x in v.split() + [k]:
        FAMILY[x] = {1: 'r8', 2: 'r16', 3: 'r32'}[1 if x[-1] in 'hl' else 3 if x[0] == 'e' else 2]


def decode(ins, base, symat, local):
    """symat(offset, ins) -> name or None for a relocated field at that offset"""
    out = []
    for i in ins:
        o = i.address - base
        sym = None
        consts = []
        ops = []
        dsym = symat(o + i.disp_offset, i) if i.disp_offset and i.disp_size == 4 else None
        isym = symat(o + i.imm_offset, i) if i.imm_offset and i.imm_size == 4 else None
        br = i.group(x86.X86_GRP_JUMP) or i.group(x86.X86_GRP_CALL)
        shape = []
        for p in i.operands:
            if p.type == x86.X86_OP_REG:
                r = i.reg_name(p.reg); ops.append(r); shape.append(FAMILY.get(r, r))
            elif p.type == x86.X86_OP_IMM:
                if br:
                    if i.group(x86.X86_GRP_CALL) or not local(p.imm):
                        sym = isym or '?'; ops.append('SYM'); shape.append('SYM')
                    else:
                        ops.append('L'); shape.append('L')
                elif isym:
                    sym = isym; ops.append('SYM'); shape.append('SYM')
                else:
                    v = p.imm & ((1 << 8 * p.size) - 1)
                    ops.append(hex(v)); shape.append('#'); consts.append(v)
            elif p.type == x86.X86_OP_MEM:
                m = p.mem
                b = i.reg_name(m.base) if m.base else ''
                x = i.reg_name(m.index) + '*%d' % m.scale if m.index else ''
                if dsym:
                    sym = dsym
                stk = b in ('ebp', 'esp')
                ds = 'SYM' if dsym else '' if not m.disp else 'local' if stk else '%+#x' % m.disp
                if m.disp and not dsym and not stk:
                    consts.append(m.disp)
                ops.append('%d[%s%s%s]' % (p.size, b, '+' + x if x else '', ds))
                shape.append('%d[%s%s%s]' % (p.size, 'stk' if stk else 'r' if b else '', '+x%d' % m.scale if m.index else '', 'SYM' if dsym else 'd' if m.disp else ''))
        mn = {'jmp': 'jmp'}.get(i.mnemonic, i.mnemonic)
        out.append(Ins(i.address, '%s %s' % (i.mnemonic, i.op_str), mn + ' ' + ','.join(ops), mn + ' ' + ','.join(shape), consts, sym))
    return out


def trim(L):
    while L and L[-1].key.split()[0] in ('nop',) or L and L[-1].key.startswith('lea') and L[-1].text.split(', ')[-1].strip('dword ptr[]+0') in L[-1].text.split(' ')[1]:
        L = L[:-1]
    return L


class World:
    def __init__(self):
        self.img = Image(IMAGE)
        self.ann = {}
        self.addr = {}
        for u in units([]):
            a = annotated(os.path.join(REPO, u)); self.ann[u] = a
            for n, x in a:
                self.addr.setdefault(x, n)
        # names of the runtime library, when the analysis output is around
        nt = os.environ.get('V20_NAMES', os.path.expanduser('~/.claude/projects/-home-stoned-Documents-GitHub-MFME/v20port/out/names.txt'))
        self.lib = {}
        if os.path.exists(nt):
            for l in open(nt, encoding='latin1'):
                p = l.split(None, 1)
                if len(p) == 2 and re.fullmatch('[0-9a-f]+', p[0]):
                    self.lib[int(p[0], 16)] = p[1].strip()
        self.starts = sorted(set(self.addr) | set(self.lib))

    def name(self, a):
        return self.addr.get(a) or self.lib.get(a) or '%06x' % a

    def walk(self, read, a, lo, hi, table):
        """follow the control flow from a; returns the instructions by address"""
        seen, todo = {}, [a]
        while todo:
            p = todo.pop()
            while lo <= p < hi and p not in seen:
                i = next(MD.disasm(read(p, 16), p, 1), None)
                if i is None:
                    break
                seen[p] = i
                p += i.size
                if i.group(x86.X86_GRP_RET):
                    break
                if i.group(x86.X86_GRP_JUMP):
                    o = i.operands[0]
                    if o.type == x86.X86_OP_IMM:
                        if lo <= o.imm < hi:
                            todo.append(o.imm)
                    elif o.type == x86.X86_OP_MEM:
                        todo += table(i)
                    if i.mnemonic == 'jmp':
                        break
        return [seen[k] for k in sorted(seen)]

    def orig(self, a):
        n = bisect.bisect_right(self.starts, a)
        hi = self.starts[n] if n < len(self.starts) else a + 0x20000
        u32 = lambda x: struct.unpack('<I', self.img.get(x, 4))[0]

        def table(i):
            t, r = i.operands[0].mem.disp, []
            while t in self.img.rel and a <= u32(t) < hi:
                r.append(u32(t)); t += 4
            return r
        L = self.walk(self.img.get, a, a, hi, table)

        def symat(o, i):
            x = a + o
            if i.group(x86.X86_GRP_CALL) or i.group(x86.X86_GRP_JUMP):
                if i.operands[0].type == x86.X86_OP_IMM:
                    return self.name(i.operands[0].imm)
            if x in self.img.rel:
                v = u32(x)
                return 'TABLE' if a <= v < hi else self.name(v)
        return trim(decode(L, a, symat, lambda t: a <= t < hi))

    def mine(self, f):
        code, n = f.code, len(f.code)
        u32 = lambda x: struct.unpack_from('<I', code, x)[0]

        def table(i):
            x = f.fix.get(i.address + i.disp_offset) if i.disp_offset else None
            if not x or x[1] != f.name:
                return []
            t, r = x[2], []
            while t in f.fix and f.fix[t][1] == f.name and 0 <= f.fix[t][2] < n:
                r.append(f.fix[t][2]); t += 4
            return r
        # calls and jumps to other functions carry a fixup; make them leave the function
        ext = {k for k, x in f.fix.items() if x[0]}
        L = self.walk_obj(f, table)

        def symat(o, i):
            x = f.fix.get(o)
            if not x:
                return None
            if x[1] == f.name and not x[0]:
                return 'TABLE'
            return omf_key(x[1]) + ('%+d' % x[2] if x[2] and not x[0] else '')
        far = {i.address for i in L if i.group(x86.X86_GRP_JUMP) and (i.address + i.imm_offset if i.imm_offset else -1) in ext}
        out = []
        for i in L:
            out += decode([i], 0, symat, lambda t, i=i: i.address not in far)
        return trim(out)

    def walk_obj(self, f, table):
        seen, todo, code, n = {}, [0], f.code, len(f.code)
        while todo:
            p = todo.pop()
            while 0 <= p < n and p not in seen:
                i = next(MD.disasm(code[p:p + 16], p, 1), None)
                if i is None:
                    break
                seen[p] = i
                p += i.size
                if i.group(x86.X86_GRP_RET):
                    break
                if i.group(x86.X86_GRP_JUMP):
                    o = i.operands[0]
                    if o.type == x86.X86_OP_IMM:
                        if i.address + i.imm_offset not in f.fix:
                            todo.append(o.imm)
                    elif o.type == x86.X86_OP_MEM:
                        todo += table(i)
                    if i.mnemonic == 'jmp':
                        break
        return [seen[k] for k in sorted(seen)]


def pair(w, u):
    """[(source name, address, Func or None)]"""
    o = os.path.join(OBJ, objname(u))
    if not os.path.exists(o):
        return None
    fs = collections.defaultdict(list)
    for f in read_obj(o):
        fs[omf_key(f.name).lower()].append(f)
    r = []
    for n, a in w.ann[u]:
        k = '::'.join(n.split('::')[-2:]).lower()
        c = fs.get(k)
        if c and len(c) > 1:            # overloads: take the most similar one
            A = [i.shape for i in w.orig(a)]
            c.sort(key=lambda f: -difflib.SequenceMatcher(None, A, [i.shape for i in w.mine(f)], False).ratio())
        r.append((n, a, c.pop(0) if c else None))
    return r


def score(A, B):
    sm = difflib.SequenceMatcher(None, [i.shape for i in A], [i.shape for i in B], False)
    exact = sum(1 for t in [0] if [i.key for i in A] == [i.key for i in B])
    ca = collections.Counter(c for i in A for c in i.consts)
    cb = collections.Counter(c for i in B for c in i.consts)
    # presence matters, repeats depend on the optimiser
    return exact, sm, sorted(set(ca) - set(cb)), sorted(set(cb) - set(ca))


def calls(L):
    return collections.Counter(i.sym.split('::')[-1].lower() for i in L if i.sym and i.key.startswith('call'))


def report(us, verbose=True):
    w = World(); rows = []; miss = []; tot = collections.Counter()
    for u in us:
        p = pair(w, u)
        if p is None:
            miss.append(u); continue
        for n, a, f in p:
            if f is None:
                tot['unpaired'] += 1; rows.append((-1, u, n, a, 'not in object')); continue
            A, B = w.orig(a), w.mine(f)
            ex, sm, x, y = score(A, B)
            r = 100.0 if ex else min(99.9, 100 * sm.ratio())
            tot['exact' if ex else 'same shape' if r == 99.9 else '>=80%' if r >= 80 else '<80%'] += 1
            note = '%d/%d' % (len(A), len(B))
            h = lambda s: ' '.join('%x' % v if v >= 0 else '-%x' % -v for v in s[:8]) + (' ..' if len(s) > 8 else '')
            if x: note += '  only v20.1: ' + h(x)
            if y: note += '  only ours: ' + h(y)
            rows.append((r, u, n, a, note))
    for r, u, n, a, note in sorted(rows):
        if verbose:
            print('%5.1f %06x %-16s %-34s %s' % (r, a, os.path.basename(u), n, note))
    print(', '.join('%s: %d' % k for k in sorted(tot.items())))
    if rows:
        print('mean similarity %.1f' % (sum(r[0] for r in rows if r[0] >= 0) / max(1, sum(r[0] >= 0 for r in rows))))
    if miss:
        print('no object (compile errors): ' + ' '.join(miss))


def audit(us):
    """differences that no compiler version or optimiser setting explains"""
    w = World()
    known = {n.split('::')[-1].lower() for v in w.ann.values() for n, _ in v}
    n = collections.Counter()

    def short(x):
        return re.sub(r'\+\d+$', '', x).split('::')[-1].lower().lstrip('_')
    for u in us:
        o = os.path.join(OBJ, objname(u))
        helpers = collections.defaultdict(list)
        for f in read_obj(o) if os.path.exists(o) else []:
            helpers[short(omf_key(f.name))].append(f)
        for name, a, f in pair(w, u) or []:
            if f is None:
                continue
            A, B = w.orig(a), w.mine(f)
            out = []
            ra, rb = ({i.key for i in L if i.key.startswith('ret')} for L in (A, B))
            if ra and rb and ra != rb:
                out.append(('parameters', '%s, ours %s' % (' '.join(sorted(ra)), ' '.join(sorted(rb)))))
            ca, cb = ({short(i.sym) for i in L if i.sym and i.key.split()[0] in ('call', 'jmp')} for L in (A, B))
            # helpers of the same unit that v20.1 does not call were inlined there
            todo, seen = [x for x in cb - ca if x in helpers], set()
            while todo:
                x = todo.pop()
                if x in seen:
                    continue
                seen.add(x); cb.discard(x)
                for g in helpers[x]:
                    c = {short(i.sym) for i in w.mine(g) if i.sym and i.key.split()[0] in ('call', 'jmp')}
                    cb |= c - seen; todo += [y for y in c - ca if y in helpers]
            ca &= known; cb &= known
            if ca - cb:
                out.append(('calls', 'missing ' + ' '.join(sorted(ca - cb))))
            if cb - ca:
                out.append(('calls', 'only ours ' + ' '.join(sorted(cb - ca))))
            # shifted offsets: the same instructions in the same place
            _, sm, _, _ = score(A, B)
            sh = collections.Counter()
            for i, j, k in sm.get_matching_blocks():
                for q in range(k):
                    x, y = A[i + q], B[j + q]
                    if x.consts != y.consts and len(x.consts) == len(y.consts):
                        for c, d in zip(x.consts, y.consts):
                            if c != d:
                                sh['%x/%x' % (c, d) if min(c, d) >= 0 else '%d/%d' % (c, d)] += 1
            if sh and sm.ratio() > 0.6:
                out.append(('constants', 'v20.1/ours ' + ' '.join(k for k, _ in sh.most_common(8))))
            for k, t in out:
                n[k] += 1
                print('%06x %-14s %-34s %-10s %s' % (a, os.path.basename(u), name, k, t))
    print(', '.join('%s: %d' % k for k in sorted(n.items())))


def diff(what):
    w = World()
    for u in w.ann:
        for n, a in w.ann[u]:
            if '%06x' % a == what.lower().replace('0x', '') or n.lower() == what.lower():
                f = next((f for m, b, f in pair(w, u) or [] if b == a), None)
                if f is None:
                    print('%s %06x: no compiled code' % (n, a)); continue
                A, B = w.orig(a), w.mine(f)
                _, sm, _, _ = score(A, B)
                print('%s  %06x  %s  %.1f%%   v20.1 | ours' % (n, a, u, 100 * sm.ratio()))
                fmt = lambda i: ('%s%s' % (i.text, '  <%s>' % i.sym if i.sym else ''))[:62] if i else ''
                for t, i, j, k, l in sm.get_opcodes():
                    for q in range(max(j - i, l - k)):
                        x = A[i + q] if i + q < j else None; y = B[k + q] if k + q < l else None
                        s = ' ' if x and y and x.key == y.key else 'r' if x and y and x.shape == y.shape and x.consts == y.consts else 'c' if x and y and x.shape == y.shape else '*'
                        print('%06x %s %-62s | %s' % (x.adr if x else 0, s, fmt(x), fmt(y)))


def dis(a):
    w = World()
    for i in w.orig(int(a, 16)):
        print('%06x %s%s' % (i.adr, i.text, '  <%s>' % i.sym if i.sym else ''))


if __name__ == '__main__':
    a = sys.argv[1:]
    if not a or a[0] not in ('build', 'report', 'audit', 'diff', 'dis') or a[0] in ('diff', 'dis') and len(a) < 2:
        sys.exit(__doc__)
    {'build': lambda: build(units(a[1:])), 'report': lambda: report(units(a[1:])),
     'audit': lambda: audit(units(a[1:])), 'diff': lambda: diff(a[1]), 'dis': lambda: dis(a[1])}[a[0]]()
