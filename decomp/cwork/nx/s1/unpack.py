import sys, hashlib
sys.path.insert(0,'decomp/tools')
import fota_pack as fp
from pathlib import Path
cfg=fp.MODELS['865']; bounds=cfg['bounds']; kv=fp.key_iv()
out=Path('decomp/cwork/nx/s1')
ship=Path('public/firmware/custom/V310.1.865.10_custom_fota.bin').read_bytes()
print('v5 sha', hashlib.sha256(ship).hexdigest(), len(ship))
(out/'v5-unpacked.raw').write_bytes(fp.unpack(ship, kv, bounds))
stock=(Path.home()/'workspace/airreps/firmware'/cfg['stock_pkg']).read_bytes()
print('stock sha', hashlib.sha256(stock).hexdigest(), 'cfg-ok', fp.digest(stock).hex()==cfg['stock_sha'])
(out/'stock-unpacked.raw').write_bytes(fp.unpack(stock, kv, bounds))
# v4 package from git history (JV2: extracted from git, sha 427ff193...)
import subprocess
v4=subprocess.run(['git','show','HEAD~0:public/firmware/custom/V310.1.865.10_custom_fota.bin'],capture_output=True)
print('HEAD pkg is v5, skip')
v4=(out/'v4-package.bin').read_bytes()
print('v4 sha', hashlib.sha256(v4).hexdigest(), len(v4))
(out/'v4-unpacked.raw').write_bytes(fp.unpack(v4, kv, bounds))
