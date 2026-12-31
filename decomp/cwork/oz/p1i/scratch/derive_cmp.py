import importlib.util, json, sys
from pathlib import Path
DECOMP = Path.home()/"workspace/airreps/oz-wt/decomp"
sys.path.insert(0, str(DECOMP/"cwork/tools")); sys.path.insert(0, str(DECOMP/"tools"))
import ft_formed as ft_new
spec = importlib.util.spec_from_file_location("ft_ir6", DECOMP/"cwork/tools/ft_formed_ir6_scratch.py")
ft_old = importlib.util.module_from_spec(spec); spec.loader.exec_module(ft_old)
img = ft_new.IMAGE.read_bytes(); addr, size = 0x081ec024, 42
for name, m in (("ir6", ft_old), ("current", ft_new)):
    s = m.derive(addr, size, img)
    f = m._fields(s)
    print(name, "args", s.get("args"), "pool", s.get("pool_consts"))
    print(name, "fields", {f"{k[0]}+{k[1]}": (v["pointer"], v["scalar"]) for k, v in f.items()})
    print(name, "sweep_vals", m.scalar_arg_values(s, img))
