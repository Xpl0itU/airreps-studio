import json, csv, hashlib
BASE=0x081CA000
on=json.load(open('decomp/cwork/ns/on-report-fresh.json'))
off=json.load(open('decomp/cwork/ns/off-report-fresh.json'))
placed=on['rust_ports']['placed']
spans={hex(int(c['addr'],16)):c['span'] for c in on['change_set'] if c['class']=='source-rust'}
seg_on=open('decomp/cwork/ns/segment-on.bin','rb').read()
seg_off=open('decomp/cwork/ns/segment-off.bin','rb').read()
raw=open('decomp/cwork/ns/v5-unpacked.raw','rb').read()
import sys; sys.path.insert(0,'decomp/tools'); import fota_pack as fp
b=fp.MODELS['865']['bounds']; ship_cm4=raw[b[1]:b[2]]
# ON-vs-OFF diff ranges
ranges=[]; s=None
for i in range(len(seg_on)):
    if seg_on[i]!=seg_off[i] and s is None: s=i
    elif seg_on[i]==seg_off[i] and s is not None: ranges.append((s,i)); s=None
if s is not None: ranges.append((s,len(seg_on)))
span_iv=sorted((int(a,16)-BASE, int(a,16)-BASE+sp) for a,sp in spans.items())
merged=[]
for a,bb in span_iv:
    if merged and a<=merged[-1][1]: merged[-1][1]=max(merged[-1][1],bb)
    else: merged.append([a,bb])
outside=[r for r in ranges if not any(a<=r[0] and r[1]<=bb for a,bb in merged)]
print(f"ONvsOFF ranges={len(ranges)} bytes={sum(e-s for s,e in ranges)} outside_placed_spans={len(outside)}")
rows=[]
for p in placed:
    a=hex(int(p['addr'],16))
    if a in spans:
        sp=spans[a]; off=int(a,16)-BASE
        pres = seg_on[off:off+sp]==ship_cm4[off:off+sp]
        rows.append(dict(record=a, entry=p['entry'], source=p['source'], config=p['config'], span_size=sp, kind='span', presence='PASS' if pres else 'FAIL', seg_on_sha=hashlib.sha256(seg_on[off:off+sp]).hexdigest()[:16], ship_sha=hashlib.sha256(ship_cm4[off:off+sp]).hexdigest()[:16]))
    else:
        rows.append(dict(record=a, entry=p['entry'], source=p['source'], config=p['config'], span_size='', kind='contained_alternate_no_span', presence='N/A-contained', seg_on_sha='', ship_sha=''))
with open('decomp/cwork/ns/ns-ws2-rust-table.csv','w',newline='') as f:
    w=csv.DictWriter(f, fieldnames=list(rows[0].keys())); w.writeheader(); w.writerows(rows)
print("rows",len(rows),"presence PASS",sum(r['presence']=='PASS' for r in rows),"FAIL",sum(r['presence']=='FAIL' for r in rows))
