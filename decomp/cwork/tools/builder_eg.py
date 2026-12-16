"""Shim: re-export verify_eg's registered builders at
module level for trace_eg3 (which merges mod.BUILDERS)."""
import importlib.util
import sys
from pathlib import Path

HERE = Path(__file__).resolve().parent
sys.path.insert(0, str(HERE))
sys.path.insert(0, str(HERE.parent.parent / "tools"))


def _load(name, fn):
    spec = importlib.util.spec_from_file_location(name, HERE / fn)
    m = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(m)
    return m


_veg = _load("verify_eg", "verify_eg.py")
BUILDERS = _veg.vdz.BUILDERS
