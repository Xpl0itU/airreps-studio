//! S865 stock function at 0x082d4914 — Rust port (Task IR5)
//! of the Task IJ4 readability rewrite in
//! `src/app/082d/app_fn_082d4914.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a notification call carries the halfword reached
//! through the double pointer at the source record + 8,
//! then the destination record at a1 + its length halfword
//! is filled: constant tag bytes at +2/+4/+3/+6/+7 and a
//! field scatter from the source record — word at +28,
//! bytes and halfwords at +12..+24 in the C's exact
//! order, odd offsets included — ending with the same
//! double-pointer halfword at +25), but what the records
//! represent is not established, so the entry keeps its
//! fn_ name. Returns a1.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082d4914(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI call and volatile accesses to the caller
    // records: the unsafe boundary.
    unsafe {
        let ub = |p: u32| core::ptr::read_volatile(p as *const u8) as u32;
        let hw = |p: u32| core::ptr::read_volatile(p as *const u16) as u32;
        let wd = |p: u32| core::ptr::read_volatile(p as *const u32);
        let sb = |p: u32, v: u32| core::ptr::write_volatile(p as *mut u8, v as u8);
        let src = wd(a0.wrapping_add(684));
        let dst = hw(a1).wrapping_add(a1);
        ext_081fd344(0, 0x060CB80B, 3, hw(wd(src.wrapping_add(8))));
        sb(dst.wrapping_add(2), 9);
        sb(dst.wrapping_add(4), 0x10);
        sb(dst.wrapping_add(3), 0);
        sb(dst.wrapping_add(6), 0x17);
        sb(dst.wrapping_add(7), 0);
        core::ptr::write_volatile(
            dst.wrapping_add(8) as *mut u32,
            wd(src.wrapping_add(28)),
        );
        sb(dst.wrapping_add(12), ub(src.wrapping_add(14)));
        sb(dst.wrapping_add(13), ub(src.wrapping_add(17)));
        sb(dst.wrapping_add(14), ub(src.wrapping_add(18)));
        core::ptr::write_volatile(
            dst.wrapping_add(15) as *mut u16,
            hw(src.wrapping_add(20)) as u16,
        );
        sb(dst.wrapping_add(17), ub(src.wrapping_add(19)));
        core::ptr::write_volatile(
            dst.wrapping_add(18) as *mut u16,
            hw(src.wrapping_add(22)) as u16,
        );
        sb(dst.wrapping_add(21), ub(src.wrapping_add(12)));
        sb(dst.wrapping_add(20), ub(src.wrapping_add(24)));
        sb(dst.wrapping_add(22), ub(src.wrapping_add(13)));
        sb(dst.wrapping_add(23), ub(src.wrapping_add(15)));
        sb(dst.wrapping_add(24), ub(src.wrapping_add(16)));
        core::ptr::write_volatile(
            dst.wrapping_add(25) as *mut u16,
            hw(wd(src.wrapping_add(8))) as u16,
        );
        a1
    }
}
