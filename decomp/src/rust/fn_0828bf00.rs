//! S865 stock function at 0x0828bf00 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828bf00.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a drain loop over the record reached through a0 + 31:
//! each pass compares the available count a1 against the
//! record's remaining need — the halfword at +4 minus one,
//! less the halfword at +6, all in 16-bit arithmetic —
//! and either satisfies it through two callee passes plus
//! a log call, or credits the remainder into the +6
//! halfword and empties the available count; the loop
//! ends when the record pointer or the available count
//! runs out, returning the last callee result or a0), but
//! what the record meters is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc2e4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826be5c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08281eba(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828bf00(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the record: the
    // unsafe boundary (caller buffer).
    unsafe {
        let hw = |p: u32| core::ptr::read_volatile(p as *const u16) as u32;
        let mut avail = a1;
        let mut ret = a0;
        loop {
            let rec = core::ptr::read_volatile(a0.wrapping_add(31) as *const u32);
            if rec == 0 || avail == 0 {
                return ret;
            }
            let f4 = hw(rec.wrapping_add(4));
            let f6 = hw(rec.wrapping_add(6));
            let dec = f4.wrapping_sub(1);
            let cnt = dec & 0xFFFF;
            let need = cnt.wrapping_sub(f6) & 0xFFFF;
            if avail >= need {
                ext_08281eba(a0.wrapping_add(0x1F), 0, dec, need);
                ext_0826be5c(rec, 0, dec, need);
                avail = avail.wrapping_add(f6.wrapping_sub(cnt)) & 0xFFFF;
                ret = ext_081fc2e4(0x0832D44F, 0x0602FC47, 1, rec);
            } else {
                core::ptr::write_volatile(
                    rec.wrapping_add(6) as *mut u16,
                    f6.wrapping_add(avail) as u16,
                );
                avail = 0;
            }
        }
    }
}
