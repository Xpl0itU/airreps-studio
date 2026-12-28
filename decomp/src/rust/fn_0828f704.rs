//! S865 stock function at 0x0828f704 — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0828/app_fn_0828f704.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a1 == 0x3F is an error path with a log pair and the
//! constant 0x03FFFFF1; otherwise the byte at a1 + a0 + 48
//! is shifted right by two into the frame slot at +1012
//! and the main callee is invoked with a selector that is
//! 2 when a2 <= 0x102 and 0xC otherwise), but what the byte
//! or the selector means is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc310(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f420(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828f704(a0: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only the slot at +1012 is
    // used, but the zeroing prelude stays, as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame slot
    // and the caller buffer: the unsafe boundary (caller
    // buffer; the frame is the chain's frame model).
    // Only the first 1024 bytes of the frame are zeroed,
    // as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if a1 == 0x3F {
            ext_081fc310(0x0830F7D5, 0x06034F85, 1, a1);
            ext_081fc7fc(0, 0x060E280Cu32.wrapping_add(0x57), 0x060E280C, 0x7C7);
            return 0x03FFFFF1;
        }
        let p = a1.wrapping_add(a0);
        let b = core::ptr::read_volatile(p.wrapping_add(48) as *const u8) as u32;
        let sh = b >> 2;
        core::ptr::write_volatile(bp.add(1012) as *mut u32, sh);
        let sel = if a2 <= 0x102 { 2 } else { 0xC };
        ext_0828f420(a0, sel, (bp as u32).wrapping_add(1012), sh)
    }
}
