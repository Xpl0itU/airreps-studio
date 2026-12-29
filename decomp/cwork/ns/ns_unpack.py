import sys, json, hashlib
sys.path.insert(0,'decomp/tools')
import fota_pack as fp
from pathlib import Path
cfg=fp.MODELS['865']; bounds=cfg['bounds']; kv=fp.key_iv()
ship=Path('public/firmware/custom/V310.1.865.10_custom_fota.bin').read_bytes()
print('ship sha', hashlib.sha256(ship).hexdigest(), len(ship))
raw=fp.unpack(ship, kv, bounds)
Path('decomp/cwork/ns/v5-unpacked.raw').write_bytes(raw)
stock=(Path.home()/'workspace/airreps/firmware'/cfg['stock_pkg']).read_bytes()
print('stock sha ok', fp.digest(stock).hex()==cfg['stock_sha'])
sraw=fp.unpack(stock, kv, bounds)
Path('decomp/cwork/ns/stock-unpacked.raw').write_bytes(sraw)
cm4=raw[bounds[1]:bounds[2]]
print('ship CM4 sha', hashlib.sha256(cm4).hexdigest())
seg=Path('decomp/cwork/ns/segment-on.bin').read_bytes()
print('fresh ON seg == ship CM4:', seg==cm4)
