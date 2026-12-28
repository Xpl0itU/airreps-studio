//! S865 stock function at 0x08264e64 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0826/app_fn_08264e64.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (the callees share a context pointer 16 bytes below the
//! frame and a tracked argument triple: a setup call, a
//! state word at frame + 1012 that starts at 0x80 and drops
//! to 0x40 when the object at a0 carries tag 2 at +16 and
//! both follow-up probes fail, then a probe whose low
//! halfword lands at frame + 1008 and a final call), but
//! what the context or the object represents is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081cb184(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081f174c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822b1f4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08264e64(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the callees receive a
    // pointer 16 bytes below it, exactly as the C passes.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame slots
    // and the object at a0: the unsafe boundary (caller
    // buffers; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let below = (bp as u32).wrapping_sub(16);
        let mut arg1 = 0x0830B160u32;
        let mut arg2 = 0x408u32;
        let mut arg3 = a3;
        ext_08309de0(below, arg1, arg2, arg3);
        arg3 = 0x80;
        core::ptr::write_volatile(bp.add(1012) as *mut u32, 0x80);
        if core::ptr::read_volatile(a0.wrapping_add(16) as *const u8) == 2 {
            let w0 = core::ptr::read_volatile(a0 as *const u32);
            let w8 = core::ptr::read_volatile(a0.wrapping_add(8) as *const u32);
            arg1 = 0x08329557;
            arg2 = 6;
            arg3 = w0;
            let mut r = ext_083056a8(w8.wrapping_add(1).wrapping_add(w0), arg1, arg2, arg3);
            if r == 0 {
                r = ext_081f174c(r, arg1, arg2, arg3);
            }
            if r == 0 {
                arg3 = 0x40;
                core::ptr::write_volatile(bp.add(1012) as *mut u32, 0x40);
            }
        }
        let h = ext_081cb184(below, arg1, arg2, arg3);
        core::ptr::write_volatile(bp.add(1008) as *mut u16, h as u16);
        ext_0822b1f4(below, arg1, arg2, arg3);
        0
    }
}
