//! S865 stock function at 0x0826eba0 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0826/app_fn_0826eba0.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a setup callee, a probe whose failure exits through a
//! cleanup callee with 0x03FFFFF1, three segment copies
//! into the object at t, a validation whose outcome picks
//! the code 0x15 or copies a halfword and picks 7, then a
//! two-word descriptor staged in the frame at
//! +992/+996 feeds the final three calls), but what the
//! objects or the codes represent is not established, so
//! the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0826e720(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0826ea28(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08270990(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282f24(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08282f54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082832ec(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08283798(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.


#[no_mangle]
pub extern "C" fn fn_0826eba0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame and the caller objects: the unsafe boundary
    // (the frame is the chain's frame model). Only the
    // first 1024 bytes of the frame are zeroed, as in
    // the C.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        ext_082832d0(a0, a1, a2, a3);
        let t = ext_0826ea28(a0, a1, a2, a3);
        if t == 0 {
            ext_082832ec(t, a1, a2, a3);
            return 0x03FFFFF1;
        }
        let seven = a1.wrapping_add(5);
        ext_08283798(t.wrapping_add(0x1D), a1.wrapping_add(3), 2, a3);
        ext_08282f24(t.wrapping_add(9), seven, 2, a3);
        let w = ext_08282f54(seven, seven, 2, a3);
        let code = if w == 0 {
            0x15
        } else {
            core::ptr::write_volatile(
                a1.wrapping_add(5) as *mut u16,
                core::ptr::read_volatile(t.wrapping_add(21) as *const u16),
            );
            7
        };
        core::ptr::write_volatile(bp.add(992) as *mut u32, 0x20050000);
        core::ptr::write_volatile(bp.add(996) as *mut u32, 0x0826E915);
        let r = ext_0826e720(a0, a1, code, 8);
        let u = ext_08270990(0, a1, code, 8);
        ext_082832ec(u, a1, code, 8);
        r
    }
}
