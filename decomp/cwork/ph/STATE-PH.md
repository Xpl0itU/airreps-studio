# STATE-PH — Task PH state (coordinator)

Base: origin/main 37fc7270e. Branch ph-followups in
~/workspace/airreps/ph-wt. Source: RESULTS-PC.md (in-tree),
~/workspace/airreps/pc-scratch/RESULTS-PC-P4.md.

Items:
1. Fix 0x0828f5bc Rust port (REAL defect, Rust-only;
   fn_diff DIVERGENT 237 comparable; ONE behavioural case:
   corpus-a `all-one`, r0 differs; 16 rows = corpus
   asymmetry). Worker: ph-wt. Gate to IDENTICAL 0/0, land
   on main byte-verified, else land nothing.
2. Trace packaged entry corruption 0x0828f5bc (stock
   f7b5 -> 31bf, 2 B at entry; record NOT placed; slice
   immediately follows placed 0x0828f5a4's form) +
   audit WHOLE placed set entry halfwords, v7 A and B.
   Diagnosis only; no v7 bytes altered. Shard:
   ~/workspace/airreps/ph-scratch/RESULTS-PH-I2.md.
3. Adjudicate 0x081cc2ac single joint-fail case (formed,
   comparable 235, divergent 0, joint_fail 1 corpus a;
   standing twins convicted 233/233). Worker: ph3-wt.
   One corrected fix authorised; else unlanded +
   adjudication is the deliverable.

Status: COMPLETE 2027-01-01. Item 1 landed on main
193fe2378 (IDENTICAL 237/237). Item 2: mechanism =
build_segment.py guard coverage gap; affected set 3
records (0x0828f5bc, 0x08263814, 0x082aeb40), A and B.
Item 3: adjudicated (b) harness artefact; not landed.
Final report: RESULTS-PH.md (this directory).
