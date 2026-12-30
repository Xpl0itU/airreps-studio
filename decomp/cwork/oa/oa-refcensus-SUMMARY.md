# OA-P0B reference census — SUMMARY

Segment: base 0x081ca000, length 1691648, sha256 `cc95be57057c00970c665756c29eb94c9d071a2f4734bdf1f289ededecb10f20`
Source image: `unpacked_V310.1.865.10_fota.bin.raw` at raw offset 0x000a8000.
Cross-checks: census summary segment block agrees on base/length/raw_offset/image: True; segment sha256 equals JV2 on-report baseline_sha256 (True) and the .10 CM4 sha recorded in decomp/cwork/RESULTS-NI.md (True). Linear Thumb decode branch sites = 120216 (thumb_branch_target docstring cites 120173 objdump-validated sites from RESULTS-LW; delta 43 not reproduced — LW's subset definition not recorded; immaterial, the image is sha-identical).
Population cross-check (refusal-classes.json vs on-report.json rust_ports.refused): only-in-classes [], only-in-on-report []. Population = 330.
z-defect records present in population: ['0x081d8d58', '0x08299468', '0x082edba0'].
Total contained census victims across population: 298 (victims keep stock bytes under the thunk route; not a blocker).

| refusal class | total | eligible | ineligible |
|---|---|---|---|
| contained-entry guard | 259 | 40 | 219 |
| guard-A displacement | 56 | 13 | 43 |
| build audit | 15 | 4 | 11 |
| **total** | 330 | 57 | 273 |

Ineligible split by blocker kind (a record can carry several blockers):

- contained-entry guard: bare_interior_sites 217, thunk_collision 7, standing_refusal 7, not_in_census 0
- guard-A displacement: bare_interior_sites 43, thunk_collision 1, standing_refusal 0, not_in_census 0
- build audit: bare_interior_sites 11, thunk_collision 0, standing_refusal 0, not_in_census 0
- **total**: bare_interior_sites 271, thunk_collision 8, standing_refusal 7, not_in_census 0
