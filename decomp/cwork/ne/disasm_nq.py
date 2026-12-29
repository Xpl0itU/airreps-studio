import json, struct, sys
from capstone import Cs, CS_ARCH_ARM, CS_MODE_THUMB
from pathlib import Path

img = Path.home().joinpath("workspace/airreps/firmware/unpacked_V310.1.865.10_fota.bin.raw").read_bytes()
BASE = 0x08122000
cen = json.load(open("decomp/census-s865.json"))
funcs = {}
for f in cen["functions"]:
    try:
        funcs[f["address"]] = f
    except Exception:
        pass
addrs = sorted(funcs)

def fsize(f):
    for k in ("size", "length", "extent"):
        if isinstance(f.get(k), int):
            return f[k]
    return 200

def containing(a):
    import bisect
    i = bisect.bisect_right(addrs, a) - 1
    if i < 0:
        return None
    f = funcs[addrs[i]]
    if addrs[i] <= a < addrs[i] + fsize(f):
        return f
    return None

def word(a):
    return struct.unpack_from("<I", img, a - BASE)[0]

md = Cs(CS_ARCH_ARM, CS_MODE_THUMB)

def dis(a, n, mark=()):
    for i in md.disasm(img[a - BASE:a - BASE + n], a):
        extra = ""
        if i.mnemonic.startswith("ldr") and "[pc," in i.op_str:
            try:
                off = int(i.op_str.split("#")[1].rstrip("]").split("]")[0], 16)
                tgt = ((i.address + 4) & ~3) + off
                extra = f"   ; [{tgt:#x}] = {word(tgt):#010x}"
            except Exception:
                pass
        m = " <<<" if i.address in mark else ""
        print(f"{i.address:#010x}  {i.mnemonic:8} {i.op_str}{extra}{m}")

if __name__ == "__main__":
    mode = sys.argv[1]
    if mode == "fn":
        for x in sys.argv[2:]:
            a = int(x, 16)
            f = funcs.get(a)
            print(f"== {a:#x} census={f}")
            dis(a, fsize(f) if f else 200)
    elif mode == "site":
        # dump the containing function of each site, marking the site
        for x in sys.argv[2:]:
            a = int(x, 16)
            f = containing(a)
            if not f:
                print(f"== site {a:#x}: no census function contains it")
                continue
            print(f"== site {a:#x} in fn {f['address']:#x} census={f}")
            dis(f["address"], fsize(f), mark={a})
    elif mode == "range":
        a = int(sys.argv[2], 16); n = int(sys.argv[3], 0)
        dis(a, n)
