import sys
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho
for e in (0x080061d0, 0x080063ac, 0x08006424, 0x08006592):
    pth, m = ho.gen(e, 0x08005e64, 0x080065f4)
    print(f"{e:#x}: descent={m['descent']} blocks={m['blocks']} ext={m['ext_calls']} rv={m['returns_value']}")
