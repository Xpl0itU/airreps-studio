#!/usr/bin/env python3
"""NC Stage 0 draft census derivation.
Evidence tiers:
 T1a own literal pool references an audio-keyword string (string recorded)
 T1b clean name / C-source filename keyword match
 T1c names.json summary/module/source keyword match
 T1d boundary-doc named function (dsp-emu/docs/cm4-dsp-boundary-cm4side.md)
 T2  call-graph neighbour (caller/callee) of a T1 record
Output: nc-census-draft.json {addr: {tiers, evidence, standing, size, caller_count}}
"""
import json, re, sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB, CS_OPT_DETAIL

WT = sys.argv[1] if len(sys.argv) > 1 else '.'
RAW = '/home/hatch/workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw'
BASE = 0x081CA000; RAW_OFF = 0xA8000; SEG_LEN = 0x19D000

img = open(RAW, 'rb').read()
seg = img[RAW_OFF:RAW_OFF + SEG_LEN]

# --- strings in segment (addr -> string), min len 5 printable
strings = {}
cur = bytearray(); start = 0
for i, b in enumerate(seg):
    if 32 <= b < 127:
        if not cur: start = i
        cur.append(b)
    else:
        if len(cur) >= 5: strings[BASE + start] = cur.decode('ascii', 'replace')
        cur = bytearray()
if len(cur) >= 5: strings[BASE + start] = cur.decode('ascii', 'replace')

AUDIO_RE = re.compile(r'(a2dp|sbc|aac|ldac|lhdc|codec|anc|peq|mic|audio|dsp|ccni|hfp|esco|sidetone|wind|voice|enc\b|afe|prompt|chime|earcon|stream.*audio|audio.*stream)', re.I)
# strings that match but are generic/false-positive prone get recorded verbatim; verification is a later step
audio_str_addr = {a: s for a, s in strings.items() if AUDIO_RE.search(s)}
print(f'strings total {len(strings)}, audio-keyword strings {len(audio_str_addr)}', file=sys.stderr)

led = json.load(open(f'{WT}/decomp/ledger.json'))
cen = json.load(open(f'{WT}/decomp/census-s865.json'))['functions']
names = json.load(open(f'{WT}/decomp/names.json'))
try: modules = json.load(open(f'{WT}/decomp/src/modules.json'))
except Exception: modules = {}

NAME_RE = re.compile(r'(a2dp|codec|sbc|aac|ldac|hfp|sco|mic|anc|peq|audio|stream|ccni|sidetone|wind|voice|enc_|_enc|dac|adc|i2s|pdm|volume|_eq\b|equaliz|dsp|prompt|chime|afe)', re.I)

# clean names from C/Rust source filenames
import glob, os
srcname = {}
for pat in ('decomp/src/app/*/*.c', 'decomp/src/rust/*.rs', 'decomp/src/bt/*/*.c'):
    for p in glob.glob(f'{WT}/{pat}'):
        m = re.search(r'__([0-9a-f]{8})\.(c|rs)$', p)
        if m: srcname['0x' + m.group(1)] = os.path.basename(p)

DOC_SET = {  # dsp-emu/docs/cm4-dsp-boundary-cm4side.md, proven there
 '0x081da06c': 'CCNI channel-0 callback: the audio/DSP message handler (boundary doc)',
 '0x081d0074': 'CCNI ISR/dispatcher over callback table 0x0830C850 (boundary doc)',
 '0x081d0134': 'CCNI default callback (ack/no-op) (boundary doc)',
 '0x081d014c': 'CCNI channel-8 callback: flag set + log (boundary doc)',
 '0x081cffcc': 'CCNI init, registers IRQ19 handler (boundary doc)',
 '0x081d053c': 'CCNI per-channel registration, called from audio-init 0x081D92F8 (boundary doc)',
 '0x081d92f8': 'big audio-init fn (boundary doc: calls CCNI registration 0x081D053C)',
 '0x08309870': 'ccni_send flash veneer (boundary doc)',
 '0x081e4fa0': 'ccni_send exception wrapper: [exception]:mcu send ccni to dsp fail (boundary doc)',
 '0x082327bc': 'direct ccni_send call site host (boundary doc)',
 '0x08232fb0': 'direct ccni_send call site host (boundary doc)',
 '0x082350fc': 'direct ccni_send call site host (boundary doc)',
}

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB); md.detail = True
draft = {}
def add(addr, tier, ev):
    d = draft.setdefault(addr, {'tiers': [], 'evidence': []})
    if tier not in d['tiers']: d['tiers'].append(tier)
    d['evidence'].append(ev)

cenmap = {('0x%08x' % f['address']): f for f in cen}
for addr, f in cenmap.items():
    a = f['address']; off = a - BASE
    code = seg[off:off + f['size']]
    hit = None
    for ins in md.disasm(code, a):
        if ins.mnemonic.startswith('ldr') and len(ins.operands) == 2:
            op = ins.operands[1]
            if op.type == 3 and op.mem.base != 0:  # MEM (ARM_OP_MEM=3)
                from capstone.arm import ARM_REG_PC
                if op.mem.base == ARM_REG_PC:
                    tgt = ((ins.address + 4) & ~3) + op.mem.disp
                    w = None
                    if BASE <= tgt < BASE + SEG_LEN:
                        w = int.from_bytes(seg[tgt - BASE:tgt - BASE + 4], 'little')
                    if w in audio_str_addr:
                        hit = audio_str_addr[w]; break
    if hit: add(addr, 'T1a', f'literal pool -> audio string "{hit}" @ {hex(w)}')

for addr in led:
    nm = srcname.get(addr)
    if nm and NAME_RE.search(nm): add(addr, 'T1b', f'source name {nm}')
    nj = names.get(addr)
    if nj and NAME_RE.search((nj.get('summary') or '') + ' ' + (nj.get('source') or '') + ' ' + (nj.get('name') or '')):
        add(addr, 'T1c', f"names.json: {nj.get('source')} :: {(nj.get('summary') or '')[:80]}")
    if addr in DOC_SET: add(addr, 'T1d', DOC_SET[addr])

t1 = set(draft)
# graph neighbours
callers = {}
for a, v in led.items():
    for c in v.get('calls') or []:
        callers.setdefault('0x%08x' % c, []).append(a)
for addr in list(t1):
    v = led.get(addr) or {}
    for c in v.get('calls') or []:
        ca = '0x%08x' % c
        if ca not in draft: add(ca, 'T2', f'callee of T1 {addr}')
    for ca in callers.get(addr, []):
        if ca not in draft: add(ca, 'T2', f'caller of T1 {addr}')

for addr, d in draft.items():
    v = led.get(addr) or {}
    cc = v.get('c_conversion') or {}
    d['standing'] = cc.get('form', 'missing')
    d['size'] = v.get('size') or (cenmap.get(addr) or {}).get('size')
    d['caller_count'] = v.get('caller_count')
    d['srcname'] = srcname.get(addr)

json.dump(draft, open(f'{WT}/decomp/cwork/nc/nc-census-draft.json', 'w'), indent=1, sort_keys=True)
from collections import Counter
print('draft records:', len(draft))
print(Counter(t for d in draft.values() for t in d['tiers']))
print('T1:', sum(1 for d in draft.values() if any(t != 'T2' for t in d['tiers'])))
print(Counter(d['standing'] for d in draft.values()))
