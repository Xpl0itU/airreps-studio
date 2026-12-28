//! S865 stock function at 0x082a13e4 — Rust port (Task IR4)
//! of the Task IJ readability rewrite in
//! `src/app/082a/app_fn_082a13e4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — resolves a
//! record: the header halfword at the first argument
//! gives a pointer p into the record, the byte at
//! p - 3 keys a lookup whose result v anchors the
//! follow-up calls at v + 0x2B0. A probe callee is
//! tried with keys 0x21, 0x17, 0x31 in order until
//! one returns nonzero; if none does, the fallback
//! callee runs. When a probe succeeds, the byte at
//! v + 46 selects between the submit callee and the
//! fallback. Returns zero on every path.

#![no_std]

extern "C" {
    fn ext_082d0ab0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d0d90(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2fdc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn lookup_with_fallbacks__082a13e4(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses over the
    // caller-supplied record: the unsafe boundary
    // (raw addresses of unprovable extent).
    unsafe {
        let header = core::ptr::read_volatile(a0 as *const u16) as u32;
        let rec = a0.wrapping_add(header);
        let key = core::ptr::read_volatile((rec as *const u8).sub(3)) as u32;
        let found = ext_082d0ab0(key, a1, a2, rec);
        let anchor = found.wrapping_add(0x2B0);
        let mut probe = 0u32;
        for k in [0x21u32, 0x17, 0x31] {
            probe = ext_082d2fdc(k, anchor, a2, rec);
            if probe != 0 {
                break;
            }
        }
        if probe == 0 {
            ext_08309150(a0, anchor, a2, rec);
            return 0;
        }
        let flag = core::ptr::read_volatile((found as *const u8).add(46)) as u32;
        if flag != 0 {
            ext_082d0d90(found, 0, a0, flag);
        } else {
            ext_08309150(a0, anchor, a2, flag);
        }
        0
    }
}
