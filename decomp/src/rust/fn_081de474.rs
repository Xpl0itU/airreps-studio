//! S865 stock function at 0x081de474 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081de474.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a register-programming script over the block at
//! 0xA2080000: the cells at +52 and +136 are plain
//! (non-volatile) word accesses in the C and are
//! transcribed as such, interleaved with callee passes
//! whose argument registers are tracked explicitly where
//! the guarded log call overwrites them; the exit checks
//! the volatile word at +116 against 0x600), but what the
//! block configures is not established, so the entry keeps
//! its fn_ name.

#![no_std]

extern "C" {
    fn ext_081de118(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de258(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081de27c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08308fc0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Register block base.
const B: u32 = 0xA2080000;

#[no_mangle]
pub extern "C" fn fn_081de474(_a0: u32, _a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and the register accesses: the unsafe
    // boundary (fixed addresses). The +52/+136 cells use
    // plain accesses, matching the C's non-volatile
    // pointer dereferences; +116 is volatile, as in the C.
    unsafe {
        let reg52 = B.wrapping_add(52) as *mut u32;
        let reg136 = B.wrapping_add(136) as *mut u32;
        let mut v = ext_081de258(0, 0x101, a2, a3);
        v = ext_081de258(2, 0x103, a2, a3);
        core::ptr::write(reg52, 0x100);
        v = ext_081de118(v, 0x103, a2, 0x100);
        core::ptr::write(reg52, 0x101);
        v = ext_081de118(v, 0x103, a2, 0x101);
        v = ext_081de27c(1, 0x103, a2, 0x101);
        let mut r1v = v | 0x80;
        let mut r2v = a2;
        v = ext_081de258(1, r1v, r2v, 0x101);
        let mut w = core::ptr::read(reg52) | 2;
        core::ptr::write(reg52, w);
        v = ext_081de118(v, r1v, r2v, w);
        w = core::ptr::read(reg52) | 6;
        core::ptr::write(reg52, w);
        v = ext_081de118(v, r1v, r2v, w);
        v = ext_08308fc0(0x3E8, r1v, r2v, w);
        w = core::ptr::read(reg52) & !4;
        core::ptr::write(reg52, w);
        v = ext_081de118(v, r1v, r2v, w);
        w = core::ptr::read(reg52) | 2;
        core::ptr::write(reg52, w);
        v = ext_081de118(v, r1v, r2v, w);
        if w & 1 != 0 {
            v = ext_08309e10(0x08339318, 0x06011182, 1, core::ptr::read(reg52));
            r1v = 0x06011182;
            r2v = 1;
        }
        core::ptr::write(reg136, 0x101);
        v = ext_081de118(v, r1v, r2v, 0x101);
        core::ptr::write(reg136, 0x201);
        v = ext_081de118(v, r1v, r2v, 0x201);
        v = ext_08308fc0(0xC8, r1v, r2v, 0x201);
        let w116 = core::ptr::read_volatile(B.wrapping_add(116) as *const u32) & 0x600;
        if w116 == 0x600 {
            return v;
        }
        ext_08309e10(
            0x08339318,
            0x060111CD,
            1,
            core::ptr::read_volatile(B.wrapping_add(116) as *const u32),
        )
    }
}
