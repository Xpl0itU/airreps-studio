# OA-P0C — refusal decomposition + compiled-size census (330 JV2-refused Rust ports)

Method: every refused record recompiled from CURRENT sources in `~/workspace/airreps/oa-wt` (JV2 built from an older commit; per-record source sha256 in oa-sizes.json makes drift visible), recipe copied exactly from `decomp/tools/build_segment.py` rust_port_entries (target by f32/f64 scan, opt from ledger `probe_semantic_build` via RUST_OPT_MAP, outliner off at z), then .ARM.exidx/.ARM.extab stripped and entry .text alignment forced to 2 before measuring, exactly as the build audit does. Extra sections = objdump -h sections with size > 0 beyond the entry .text, excluding .comment/.ARM.attributes/.symtab/.strtab/.shstrtab/.debug*/.note* and the stripped unwind sections.

Cross-check: refusal-classes.json total = 330, on-report.json rust_ports.refused total = 330, address sets equal = True.
Outcomes: {'ok': 330} (ok = compiled, exactly 1 defined text symbol).

ALL: n=330, measured=330, total audited .text = 51336 B, overshoot<=0: 5/330

Fit table (all classes, smallest-first):

| cave budget | records that fit | bytes used |
|---|---|---|
| 4096 | 62 | 4092 |
| 8192 | 107 | 8138 |
| 16384 | 178 | 16310 |
| 32768 | 275 | 32666 |
| 65536 | 330 | 51336 |

## contained-entry guard

- count: 259 (measured ok: 259)
- sum of audited .text sizes (= total cave demand if all rescued): 38932 B
- overshoot (audited - census span): min -37860, median 44, p90 104, max 404
- records with overshoot <= 0: 3/259
- audited size: min 6, median 122, max 858
- outlier note: min overshoot -37860 is 0x081d4440, whose census span is 38072 (a container span) vs audited 212; excluding it, contained-class overshoot min is -54-class range. Spot check: 0x0822d1fc recompiled independently, .text.fn_0822d1fc = 0x35a = 858 B, matches oa-sizes.json; source sha256 matches too.

| cave budget | records that fit | bytes used |
|---|---|---|
| 4096 | 60 | 4070 |
| 8192 | 103 | 8102 |
| 16384 | 168 | 16326 |
| 32768 | 245 | 32652 |
| 65536 | 259 | 38932 |

- records with extra allocated sections in current compile: 0/259

## guard-A displacement

- count: 56 (measured ok: 56)
- sum of audited .text sizes (= total cave demand if all rescued): 10002 B
- overshoot (audited - census span): min 4, median 48.0, p90 128, max 272
- records with overshoot <= 0: 0/56
- audited size: min 48, median 135.0, max 694

| cave budget | records that fit | bytes used |
|---|---|---|
| 4096 | 37 | 4088 |
| 8192 | 52 | 7962 |
| 16384 | 56 | 10002 |
| 32768 | 56 | 10002 |
| 65536 | 56 | 10002 |

- records with extra allocated sections in current compile: 0/56

## build audit

- count: 15 (measured ok: 15)
- sum of audited .text sizes (= total cave demand if all rescued): 2402 B
- overshoot (audited - census span): min -54, median 62, p90 104, max 140
- records with overshoot <= 0: 2/15
- audited size: min 36, median 168, max 298

| cave budget | records that fit | bytes used |
|---|---|---|
| 4096 | 15 | 2402 |
| 8192 | 15 | 2402 |
| 16384 | 15 | 2402 |
| 32768 | 15 | 2402 |
| 65536 | 15 | 2402 |

Audit subclass split (by CURRENT compile): {'bss-bearing': 10, 'rodata-only': 5}

| addr | subclass | audited | span | overshoot | extra sections |
|---|---|---|---|---|---|
| 0x081ccf70 | bss-bearing | 196 | 92 | 104 | .bss._RNvCs6xfGq8z77we_29set_bit_in_register__081ccf703SHC=4 |
| 0x081dece0 | rodata-only | 200 | 138 | 62 | .rodata..Lanon.276657a8fbda643d4bd74b2d3cd4c823.0=20 |
| 0x081f0b4c | bss-bearing | 298 | 158 | 140 | .bss._RNvCs8ntPsE0g9Cd_11fn_081f0b4c5FRAME=2048 |
| 0x081f8d70 | rodata-only | 130 | 184 | -54 | .rodata._RNvCs1GpKt90ETZL_33record_key_accept_check__081f8d705FRAME=2048 |
| 0x0821ab20 | bss-bearing | 126 | 86 | 40 | .bss._RNvCs6FTgvHtmZhn_11fn_0821ab205FRAME=2048 |
| 0x0823cb08 | bss-bearing | 182 | 124 | 58 | .bss._RNvCscmInvk8BQaI_11fn_0823cb085FRAME=2048 |
| 0x08240b68 | bss-bearing | 84 | 46 | 38 | .bss._RNvCsgHkbIZHhQbR_11fn_08240b685FRAME=2048 |
| 0x08240c60 | bss-bearing | 168 | 80 | 88 | .bss._RNvCs2W1hmVqIh9V_11fn_08240c605FRAME=2048 |
| 0x0824511c | bss-bearing | 128 | 106 | 22 | .bss._RNvCsltvVie6sSmg_30pack_fields_and_send__0824511c5FRAME=2048 |
| 0x08265d38 | bss-bearing | 190 | 104 | 86 | .bss._RNvCskgQar2daW4l_11fn_08265d385FRAME=2048 |
| 0x0827acc0 | bss-bearing | 246 | 144 | 102 | .bss._RNvCsaAGY9Ivs9Ft_11fn_0827acc05FRAME=2048 |
| 0x082969e8 | bss-bearing | 170 | 82 | 88 | .bss._RNvCs3FabQk2U993_11fn_082969e85FRAME=2048 |
| 0x082a13e4 | rodata-only | 120 | 90 | 30 | .rodata..Lanon.b7b75b2a18767ab24f0eae7c43598103.0=12 |
| 0x082aeb40 | rodata-only | 36 | 50 | -14 | .rodata..Lswitch.table.index_code_table_write=5 |
| 0x082fd580 | rodata-only | 128 | 66 | 62 | .rodata._RNvCsi26WNu9awE0_11fn_082fd5805FRAME=2048 |

- records with extra allocated sections in current compile: 15/15
