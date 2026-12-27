import sys, json
sys.path.insert(0, 'decomp/cwork/boot-ho')
sys.path.insert(0, '/home/hatch/.local/lib/python3.12/site-packages')
sys.path.insert(0, 'decomp/tools')
import ho
for e in (0x080068b0, 0x080068e0):
    pth, m = ho.gen(e, 0x080068b0, 0x08006ba8)
    print(f"{e:#x}: descent={m['descent']} blocks={m['blocks']} ext={m['ext_calls']} rv={m['returns_value']}")
    r = ho.probe_entry(e, 0x080068b0, 0x08006ba8, pth)
    print("  ", r["verdict"], "|", r["detail"])
    json.dump(r, open(f'decomp/cwork/boot-hp/probe-{e:08x}.json', 'w'), indent=1)
