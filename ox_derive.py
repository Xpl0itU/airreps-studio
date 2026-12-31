import json, csv, re, collections, os
OX='/home/hatch/workspace/airreps/ox-wt'
JV='/home/hatch/workspace/airreps/jv4-wt'
NXOA='/home/hatch/workspace/airreps/nxoa-wt'
NX2='/home/hatch/workspace/airreps/nx2-wt'
OUT='/home/hatch/workspace/goals/airreps-studio-tigerbuilder-emulator-firmware-analysis/files/port-coverage.csv'
AGG='/home/hatch/workspace/airreps/ox-wt/ox-aggregates.json'

led=json.load(open(f'{OX}/decomp/ledger.json'))
boot=json.load(open(f'{OX}/decomp/ledger-bootregion.json'))['functions']
s6={r['address'].lower():r for r in csv.DictReader(open(f'{OX}/decomp/cwork/nb-benchmarks-snapshot6.csv'))}
nx={r['record'].lower():r for r in csv.DictReader(open(f'{OX}/decomp/cwork/nx/nx-master-account.csv'))}
nx2={r['record'].lower():r for r in csv.DictReader(open(f'{NX2}/decomp/cwork/nx2/nx2-master-account.csv'))}
nxoa={r['entry'].lower():r for r in csv.DictReader(open(f'{NXOA}/decomp/cwork/nxoa/nxoa-master-account.csv'))}
nxoi={r['entry'].lower():r for r in csv.DictReader(open(f'{NXOA}/decomp/cwork/nxoi/nxoi-master-account.csv'))}
audio=json.load(open(f'{OX}/decomp/cwork/nc/nc-audio-census.json'))
audio={k.lower():v for k,v in audio.items()}
pa=json.load(open(f'{JV}/decomp/cwork/jv4/placed-a.json'))
pb=json.load(open(f'{JV}/decomp/cwork/jv4/placed-b.json'))
inspan={e['addr'].lower() for e in pa['in_span']}
reloc={e['addr'].lower() for e in pa['relocated']}
bonly={e['addr'].lower() for e in pb['in_span']+pb['relocated']} - inspan - reloc
reloc_md=open(f'{JV}/decomp/cwork/jv4/RESULTS-RELOCATION-JV4.md').read()
unplaced46={a.lower() for a in re.findall(r'0x[0-9a-fA-F]{8}', reloc_md)}

def rs_ref(r):
    cc=r.get('c_conversion') or {}
    for src in (r.get('source'), cc.get('source'), (cc.get('proof') or {}).get('source') if isinstance(cc.get('proof'),dict) else None):
        if isinstance(src,str) and src.endswith('.rs'): return src
    return None

HANDOVER={'0x082954dc','0x08295d64','0x0827cbd8','0x081fa540','0x081fab14'}
AUDIO_AREA={'CONTROL':'audio control','DSP-IPC':'audio DSP link','MIC-IN':'microphone input','CODEC':'audio codec','OUTPUT':'audio output','ANC-MIC':'noise cancelling (ANC)'}

def area(addr, track):
    if track=='boot': return 'boot/startup'
    av=audio.get(addr)
    if av and av.get('verdict')=='AUDIO': return AUDIO_AREA.get(av.get('class'),'audio (class not recorded)')
    if addr in HANDOVER: return 'Bluetooth connection handling (handover/role)'
    return 'system/internal — area not recorded'

def verdict(addr):
    if addr=='0x082d4e24': return 'VALIDATED (OE fix, OE-CHECK re-validation; NX-2 had convicted it)'
    if addr in nxoi: return 'VALIDATED (NX-OI, supersedes NX-OA)'
    if addr in nx2: return nx2[addr]['verdict']+' (NX-2)'
    if addr in nxoa: return nxoa[addr]['nxoa_verdict']+' (NX-OA)'
    if addr in nx: return nx[addr]['class']+' (NX)'
    return 'not recorded'

def num(v):
    try: return int(v)
    except: return ''

rows=[]
for a,r in sorted(led.items()):
    a=a.lower()
    cc=r.get('c_conversion') or {}
    form=cc.get('form') or ''
    diss=form.startswith('dissolved')
    cstate='dissolved' if diss else ('in C' if form.startswith('C-') else 'assembly-only')
    rs = rs_ref(r)
    ported = (a in s6) or (rs is not None)
    placed = 'A in-span' if a in inspan else ('A relocated' if a in reloc else ('B only' if a in bonly else 'no'))
    s=s6.get(a,{})
    rows.append(dict(track='main',address=a,name=r.get('name') or '',region=f"bank 0x{int(a,16)>>16:04x}",
        c_state=cstate,c_form=form,rust_state='ported' if ported else 'not ported',
        validation=verdict(a),placed_v7=placed,area=area(a,'main'),
        audio_class=(audio.get(a) or {}).get('class') or '',
        c_before=num(s.get('c_before_insns','')),c_after=num(s.get('c_after_insns','')),
        rs_before=num(s.get('rs_before_insns','')),rs_after=num(s.get('rs_after_insns','')),
        oc_status=s.get('oc_status','') if s else '',in_v5='yes' if (nx.get(a) or {}).get('in_v5_placed')=='True' else ''))
for a,r in sorted(boot.items()):
    a=a.lower()
    form=(r.get('c_conversion') or {}).get('form') or ''
    cstate='in C' if form.startswith('C-') else 'assembly-only'
    rows.append(dict(track='boot',address=a,name=r.get('name') or '',region='bootregion 0x0800',
        c_state=cstate,c_form=form,rust_state='not ported',validation='not recorded',placed_v7='no',
        area='boot/startup',audio_class='',c_before='',c_after='',rs_before='',rs_after='',oc_status='',in_v5=''))

os.makedirs(os.path.dirname(OUT),exist_ok=True)
cols=['track','address','name','region','c_state','c_form','rust_state','validation','placed_v7','area','audio_class','c_before','c_after','rs_before','rs_after','oc_status','in_v5']
with open(OUT,'w',newline='') as f:
    f.write('# port-coverage.csv — Task OX derivation, sources: decomp/ledger.json + ledger-bootregion.json (origin/main f17cbfc17), nb-benchmarks-snapshot6.csv, NX/NX-2/NX-OA/NX-OI master accounts, JV4 placed-a/placed-b.json + RESULTS-RELOCATION-JV4.md (branch jv4 0cef96d89), nc-audio-census.json. area rule: boot track = boot/startup; audio-census AUDIO verdict = its class; named handover set = Bluetooth connection handling; else system/internal — area not recorded.\n')
    w=csv.DictWriter(f,fieldnames=cols); w.writeheader(); w.writerows(rows)

M=[r for r in rows if r['track']=='main']
B=[r for r in rows if r['track']=='boot']
act=[r for r in M if r['c_state']!='dissolved']
agg={}
agg['ledger_total']=len(M); agg['dissolved']=sum(1 for r in M if r['c_state']=='dissolved')
agg['active']=len(act)
agg['c_in']=sum(1 for r in act if r['c_state']=='in C')
agg['asm_only']=sum(1 for r in act if r['c_state']=='assembly-only')
agg['rust_ported_active']=sum(1 for r in act if r['rust_state']=='ported')
agg['rust_ledger_ref']=sum(1 for r in act if rs_ref(led[r['address']]) is not None)
agg['snap6_rows']=len(s6)
agg['both']=agg['rust_ported_active']  # every port stands on a C conversion; verified below
agg['ported_without_c']=[r['address'] for r in act if r['rust_state']=='ported' and r['c_state']!='in C']
agg['c_only']=agg['c_in']-agg['rust_ported_active']
agg['neither']=agg['asm_only']
agg['boot_total']=len(B); agg['boot_c']=sum(1 for r in B if r['c_state']=='in C'); agg['boot_asm']=sum(1 for r in B if r['c_state']=='assembly-only')
agg['boot_forms']=dict(collections.Counter(r['c_form'] for r in B))
agg['forms_active']=dict(collections.Counter(r['c_form'] for r in act))
# banks
banks={}
for r in act:
    b=banks.setdefault(r['region'],[0,0,0]); b[0]+=1
    if r['c_state']=='in C': b[1]+=1
    if r['rust_state']=='ported': b[2]+=1
agg['banks']=banks
# validation
agg['val_pool']=dict(collections.Counter(r['validation'] for r in act if r['rust_state']=='ported'))
agg['nx_class']=dict(collections.Counter(nx[a]['class'] for a in nx))
agg['oc_status']=dict(collections.Counter(s6[a].get('oc_status','') for a in s6))
# placement
port=[r for r in act if r['rust_state']=='ported']
agg['placed']=dict(collections.Counter(r['placed_v7'] for r in port))
agg['unplaced46_in_ported']=sorted(unplaced46 & {r['address'] for r in port} - inspan - reloc - bonly)
agg['v5_placed']=sum(1 for r in port if r['in_v5']=='yes')
agg['v5_only']=sum(1 for r in port if r['in_v5']=='yes' and r['placed_v7']=='no')
# areas
ar={}
for r in act:
    x=ar.setdefault(r['area'],[0,0,0]); x[0]+=1
    if r['c_state']=='in C': x[1]+=1
    if r['rust_state']=='ported': x[2]+=1
agg['areas']=ar
agg['area_placed']={a:dict(collections.Counter(r['placed_v7'] for r in act if r['area']==a)) for a in ar}
# perf
def perf(rs):
    cb=sum(r['c_before'] for r in rs if isinstance(r['c_before'],int) and isinstance(r['c_after'],int))
    ca=sum(r['c_after'] for r in rs if isinstance(r['c_before'],int) and isinstance(r['c_after'],int))
    rb=sum(r['rs_before'] for r in rs if isinstance(r['rs_before'],int) and isinstance(r['rs_after'],int))
    ra=sum(r['rs_after'] for r in rs if isinstance(r['rs_before'],int) and isinstance(r['rs_after'],int))
    n=sum(1 for r in rs if isinstance(r['c_after'],int) and isinstance(r['rs_after'],int))
    return dict(n=n,c_before=cb,c_after=ca,rs_before=rb,rs_after=ra)
comp=[r for r in port if not r['oc_status']]
fz=[r for r in comp if (s6[r['address']].get('verify_before_class')=='sim-render-frame')]
agg['perf_all']=perf(comp); agg['perf_framezero']=perf(fz); agg['perf_ordinary']=perf([r for r in comp if r not in fz])
agg['perf_audio']=perf([r for r in comp if r['area'].startswith('audio') or r['area'].startswith('microphone') or r['area'].startswith('noise')])
json.dump(agg,open(AGG,'w'),indent=1)
print(json.dumps({k:agg[k] for k in ['ledger_total','dissolved','active','c_in','asm_only','rust_ported_active','rust_ledger_ref','snap6_rows','ported_without_c','boot_total','boot_c','boot_asm','placed','v5_placed','v5_only','unplaced46_in_ported']},indent=1))
print('perf_all',agg['perf_all']); print('perf_fz',agg['perf_framezero']); print('perf_ord',agg['perf_ordinary']); print('perf_audio',agg['perf_audio'])
print('areas',json.dumps(agg['areas'],indent=0))
