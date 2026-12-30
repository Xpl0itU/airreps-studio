import json, csv
cfg=json.load(open('decomp/cwork/nx/r1/cfg-summary.json'))
meta=json.load(open('decomp/cwork/nx/r1/meta.json'))
# verdicts: record -> (verdict, finding_ref, uncovered_note, entry_notes)
F={
"0x081d1738":("FINDING","F1","tail target 0x081d1608 is outside the record span and outside every gate model; a0 in {7,8,9} and a0>11 paths do return a0 in stock too","no push at entry; tail-branches out of span; no r4-r11 live-in in the head block"),
"0x081d7508":("FINDING","F2","tail target 0x081d9428 outside span/model on every path","no prologue; unconditional tail branch out of span"),
"0x081d9e5c":("FINDING","F3+F4","continuation 0x081d9dde and dispatch tree 0x081d9e68.. are outside the record's modelled span; census span (516 B) is the enclosing function's body, not this record","NOT a standalone entry: reached only by beq from 0x081d9e22/0x081d9e94 inside the enclosing function, whose r4/r5/r6/sp frame the continuation at 0x081d9dde requires; the head block itself reads only r0"),
"0x081dbf6c":("FINDING","F5","tail target 0x081dbaa0 outside span/model; taken only when flag&1 and value byte==0","none"),
"0x081dec34":("FINDING","F6","tail via 0x081de118 -> 0x081de0a4 outside span/model; taken for a0 in {0,1,2}","frame-model record (frame+1004 staging); frame addresses do not escape except the modelled stack slot"),
"0x081df6e0":("FINDING","F7","both exits are tail branches out of span (0x081df604 in-range, 0x08267e20 out-of-range); neither body is in any gate model","none"),
"0x081e31bc":("FINDING","F8","tail via veneer 0x0830a170 to ROM 0x04002ec4 outside span/model, on every path","no prologue; unconditional tail branch out of span"),
"0x081e4da8":("FINDING","F9","success-path tail to error handler 0x08267e20 outside span/model","none"),
"0x081e61a8":("FINDING","F10","success-path tail to error handler 0x08267e20 outside span/model","none"),
"0x081f2e9c":("FINDING","F12","success-path tail to 0x081ecd40 outside span/model","frame record stores in stock are dead (no address escapes); port drops frame, consistent"),
"0x081f41bc":("FINDING","F13","both accept-path tails (0x081f4050 for h==0x210, 0x081f3ff8 for h==0x211) outside span/model","none"),
"0x081f4838":("FINDING","F11","tail to 0x081ebdfc outside span/model, on every path; return value (0xd) coincidentally matches","none"),
"0x081f8a20":("FINDING","F14","tbb cases d=1..8 are tail branches to 8 handler functions (0x081f85e8,0x081f8688,0x081f8778,0x081f88c0,0x081f8926,0x081f8978,0x081f89ba,0x081f89de), all outside span/model; census calls=[] missed them entirely","tbb dispatcher; entry reads only r0 (record ptr) and forwards r0/r1(=a2)/r2 to handlers"),
"0x0820fc80":("FINDING","F15","indirect tail bx r3 through word at [v+16] outside span/model; taken when byte14 bit1 clear (including the v==0 fallthrough)","none"),
"0x082131d4":("FINDING","F16","match-path tail via 0x0820e48e -> 0x082665c0 (clear callee) outside span/model","none"),
"0x08222f38":("FINDING","F23","claim-path indirect tail bx ip through word at [node+0x24] outside span/model","none"),
"0x08226c14":("FINDING","F17","n/a (divergence is a memory-source difference, not a block)","FRAME-GEOMETRY: stock reads its 5th (stack) argument at entry sp+0 ([sp,#0x78] after push+sub); the port reads frame+1024 inside its own uninitialised 2048 B frame. Caller thunk 0x8235bd4 forwards the stack word explicitly (ldr r4,[sp,#0x10]; str r4,[sp]; bl)."),
"0x0823ca1c":("FINDING","F18","v!=0 path is a tail call to 0x08309260 (args 0x08339238/0x0609D290/0/1, literals verified from the pool); the C twin misread the tail call's first argument as a return constant","none"),
"0x0823cce8":("FINDING","F21","tails to 0x0823c9b4 (v==3, v==5) and 0x0823cc90 (v==0x14) outside span/model","none"),
"0x08240a0c":("FINDING","F19","both early-return paths tail to 0x082409c8 outside span/model","none"),
"0x08245604":("FINDING","F20","final tail to 0x08244bec outside span/model, on every path","none"),
"0x08254a7c":("FINDING","F22","v==0 path is a tail call to 0x08309e10 (args 0x08339008/0x060AFBDD/0/0, literals verified); the C twin misread the tail call's first argument as a return constant","none"),
}
S={
"0x0823cce8":"S1 (in addition to F21): ext_081d0efe's r1 - stock register flow gives r1=0x0609D4FC at the call site unless thunk target 0x081d341c (via 0x081d0f02) rewrites r1; C/Rust pass u (the 0x081d0f02 result). Settle by tracing 0x081d341c's exit register state.",
"0x082476bc":"S3: Rust reads the source records with plain (non-volatile) reads where the C twin uses volatile reads; the table is RAM (0x1423AD10), so no observable difference is expected - noted, not a finding.",
}
rows=[]
for a,v in meta.items():
    c=cfg[a]; ns=v['ns']; cov=ns['recorded_block_coverage']
    if cov=='not-in-ledger-proof-text':
        covered=f"not recorded (gate corpus a: {ns['recorded_cases']} comparable / 0 divergent per NS fresh fn_diff; corpus b: {ns['fresh_b_comparable']} comparable / 0 divergent)"
        unc="per-block coverage not recorded in any artefact; cannot be derived - see RESULTS §4"
    else:
        covered=f"{cov} (gate's own CFG, ledger proof text via NS table)"
        unc="none per gate CFG; gate-block to audit-CFG range mapping not recorded in artefacts"
    verdict,ref="clean",""
    notes="no r4-r11 live-in at entry (linear scan of stock disasm); args r0-r3 only"
    if a in F:
        verdict,ref,unc2,notes=F[a][0],F[a][1],F[a][2],F[a][3]
        unc=unc2+"; plus: "+unc
    if a in S: notes=notes+" | "+S[a]
    if a=="0x081d9e5c": notes=F[a][3]
    rows.append({"record":a,"blocks_total":c["blocks"],"blocks_gate_covered":covered,"uncovered_blocks":unc,"entry_state_notes":notes,"ram_copy":"none (segment-wide aligned (src,dst,len) copy-descriptor scan: 0 hits; all call/branch targets are flash VMA; LZ harvest absence is the known blind spot, not evidence of RAM execution)","verdict":verdict,"finding_ref":ref})
with open('decomp/cwork/nx/r1/nx-r1.csv','w',newline='') as f:
    w=csv.DictWriter(f,fieldnames=list(rows[0])); w.writeheader(); w.writerows(rows)
print("rows",len(rows),"findings",sum(1 for r in rows if r['verdict']=='FINDING'),"clean",sum(1 for r in rows if r['verdict']=='clean'))
