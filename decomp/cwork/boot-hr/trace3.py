import sys
sys.path.insert(0, 'decomp/cwork/boot-hr')
import hr_lib as H
import bootregion_probe as bp
# monkeypatch: wrap _run_stubbed to capture the hit sequence via a tracing hit set
class TraceSet(set):
    def __init__(self): super().__init__(); self.seq = []
    def add(self, x):
        if not self.seq or self.seq[-1] != x: self.seq.append(x)
        super().add(x)
hits = TraceSet()
regs, seed = bp._stub_cases(H.E)[0]
o, oe = bp._run_stubbed(H.ORIG, H.E, H.ho.BASELINE, regs, seed, H.CALLEES,
                        None, hits, pokes=tuple(H.ZERO_POKES) + ((0x040093CC, 2, 0),))
print("err:", oe)
seq = [a for a in hits.seq if 0x08006E00 <= a < 0x08007200]
blocks = H.BLOCKS
hit_blocks = []
for a in seq:
    for b, en in blocks.items():
        if b <= a < en and (not hit_blocks or hit_blocks[-1] != b):
            hit_blocks.append(b)
print("blocks in 6e00-7200:", [hex(x) for x in hit_blocks])
