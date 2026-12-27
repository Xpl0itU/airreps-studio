import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho, bootregion_probe as bp
from pathlib import Path
import importlib.util
spec = importlib.util.spec_from_file_location("tr", "decomp/cwork/boot-hp/trace_runner.py")
# reuse run_traced by importing the module would execute its main; copy the function via exec of the top part
src = open('decomp/cwork/boot-hp/trace_runner.py').read()
head = src[:src.index('ENTRY = 0x08006424')]
exec(head)
cfg = bp.COMPILERS['gcc13']
obj = bp.compile_obj(cfg, Path('decomp/cwork/boot-hp/trace_arm.c'), '-Os', 'hpt_08006424')
import subprocess as sp
ld = bp.BUILD / 'hpt_link.ld'
ld.write_text("ext_08006592 = 0x08006592;\nSECTIONS {\n"
              "  .text.func_08006424 0x08006424 : { *(.text.func_08006424) }\n"
              "  .trbuf 0x08007000 : { *(.trbuf) }\n"
              "  /DISCARD/ : { *(.ARM.attributes) *(.comment) *(.note*) }\n}\n")
elf = bp.BUILD / 'hpt_08006424.elf'
bp.run([cfg['ld'], '-T', str(ld), '-o', str(elf), str(obj)])
outb = bp.BUILD / 'hpt_08006424.bin'
bp.run([cfg['objcopy'], '-O', 'binary', str(elf), str(outb)])
cand = outb.read_bytes()
print("traced cand len", len(cand))
case = json.load(open('decomp/cwork/boot-hp/divcase-08006424.json'))
regs, seed = case['regs'], case['seed']
# run_traced returns regs only; patch: rerun with a raw uc by copying its body is complex.
# Instead: run via run_traced for the verdict, and read tr_buf by re-running with bp._run_stubbed
# won't expose memory. Use run_traced's log: not needed. Do a direct _run_stubbed and then
# read memory from a fresh identical run is impossible (uc discarded). So: monkeypatch -
# simplest: replicate run but capture uc via the log list closure is not available.
# Fallback: use run_traced and ALSO dump tr_buf by scanning: the buffer is inside the
# candidate image in memory; _run_stubbed returns stack+mem but region excluded.
out, err, log, uc = run_traced(cand, 0x08006424, ho.BASELINE, regs, seed, frozenset([0x08006592]), start=0x08006424)
print("exit", [hex(x) for x in out[:4]] if out else err)
import subprocess
r = subprocess.run([cfg['nm'], str(bp.BUILD / 'hpt_08006424.elf')], capture_output=True, text=True)
taddr = None
for line in r.stdout.splitlines():
    if line.strip().endswith(' tr_buf'): taddr = int(line.split()[0], 16)
print("tr_buf at", hex(taddr) if taddr else None)
raw = bytes(uc.mem_read(taddr, 4 * 400))
import struct
w = struct.unpack('<400I', raw)
n = w[0]
print("records:", n // 6)
for k in range(0, min(n, 6 * 60), 6):
    print(f"L{w[k+1]:08x} r0={w[k+2]:08x} r1={w[k+3]:08x} r4={w[k+4]:08x} r5={w[k+5]:08x} r6={w[k+6]:08x}")
