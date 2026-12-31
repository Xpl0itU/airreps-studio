//! S865 stock function at 0x0825644c — Rust port (Task IR6)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_0825644c.c`. Written to the Task
//! IX idiom standard v2: each FFI call in its own unsafe
//! block, control flow in safe code, no memory accesses
//! of its own. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the flow is fully traced
//! (a lookup callee's nonzero result is handed straight
//! to a second callee and returned; on a zero result a
//! fixed log call runs and its result feeds two further
//! calls before returning 1), but the callees' work is
//! not established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08255d18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08255f08(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08256e98(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08257204(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082578a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082578e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0825644c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let v = unsafe { ext_08256e98(a0, a1, a2, a3) };
    if v != 0 {
        // Task OI: stock calls 0x08257204, then
        // tail-branches to 0x08255f08 with (result, 1, v,
        // a3); the port returned the call result.
        let v2 = unsafe { ext_08257204(v, a1, v, a3) };
        return unsafe { ext_08255f08(v2, 1, v, a3) };
    }
    let t = unsafe { ext_08309260(0x08338F98, 0x060B1F8C, 0, a3) };
    unsafe { ext_082578a8(t, 0x060B1F8C, 0, a3) };
    unsafe { ext_082578e0(1, 0x060B1F8C, 0, a3) };
    // Task OI: stock tail-branches to 0x08255d18 with
    // (1, 0x060B1F8C, 0, a3); the port returned 1.
    unsafe { ext_08255d18(1, 0x060B1F8C, 0, a3) }
}
