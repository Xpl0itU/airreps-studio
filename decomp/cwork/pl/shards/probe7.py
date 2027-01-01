CT = open('/home/hatch/workspace/airreps/apple-firmware/carved_Pro3_9B47/12_CTAB.bin','rb').read()
def lsb_bits(bts): return ''.join(f'{x:08b}'[::-1] for x in bts)
bits = lsb_bits(CT[0x4DB454:0x4DB454+21])
b3 = [('L',4),('C',4),('L',12),('C',4),('L',2),('C',5),('L',3),('C',1),
      ('L',7),('C',4),('L',25),('C',2),('L',1),('C',5),('L',1),('C',1),
      ('L',1),('C',6),('C',6),('L',2),('C',8),('L',4),('C',5),('L',10),('C',7)]
pos=32
print('head bits[0:32]:', bits[:32])
for i,(t,n) in enumerate(b3):
    want='1' if t=='L' else '0'
    seg=bits[pos:pos+n]
    mark='OK ' if seg==want*n else 'BAD'
    print(f'op{i:2d} {t}{n:2d} @{pos:3d} {mark} got {seg!r} next8 {bits[pos+n:pos+n+8]!r}')
    if seg!=want*n: break
    pos+=n
print('consumed to', pos, 'of', len(bits), 'leftover:', bits[pos:])
