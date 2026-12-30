import sys, hashlib
sys.path.insert(0,'decomp/tools')
import fota_pack as fp
from pathlib import Path
cfg=fp.MODELS['865']; bounds=cfg['bounds']; kv=fp.key_iv()
out=Path('decomp/cwork/nx/s2')
ship=Path('public/firmware/custom/V310.1.865.10_custom_fota.bin').read_bytes()
print('v6 sha', hashlib.sha256(ship).hexdigest(), len(ship))
(out/'v6-unpacked.raw').write_bytes(fp.unpack(ship, kv, bounds))
stock=(Path.home()/'workspace/airreps/firmware'/cfg['stock_pkg']).read_bytes()
print('stock sha', hashlib.sha256(stock).hexdigest(), 'cfg-ok', fp.digest(stock).hex()==cfg['stock_sha'])
(out/'stock-unpacked.raw').write_bytes(fp.unpack(stock, kv, bounds))
v5=(out/'v5-package.bin').read_bytes()
print('v5 sha', hashlib.sha256(v5).hexdigest(), len(v5))
(out/'v5-unpacked.raw').write_bytes(fp.unpack(v5, kv, bounds))
