//! S865 stock function at 0x081d5808 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/081d/app_fn_081d5808.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081d1588(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d4da8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081d5808(_a0: u32, _a1: u32, _a2: u32, ctx: u32) -> u32 {
    // The C's 2048-byte frame; the first callee fills the
    // five-byte buffer at frame + 1008 and the code then
    // reads and rewrites its bytes at +1012 and +1010, so
    // the zeroing prelude stays.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let mut t = ext_081d4da8(0x11D, frame_addr.wrapping_add(1008), 5, ctx);
        if t != 1 {
            return t;
        }
        let b = core::ptr::read_volatile(0x14209954 as *const u8) as u32;
        if b >= 2 {
            let v = core::ptr::read_volatile(bp.add(1012)) as u32;
            ext_081d1588(0x102, 0x3F, 5, v >> 2);
        }
        let v2 = (core::ptr::read_volatile(bp.add(1012)) as u32) & 3;
        core::ptr::write_volatile(bp.add(1012), v2 as u8);
        ext_081d1588(0x106, 3, 1, v2);
        let v3 = core::ptr::read_volatile(bp.add(1010)) as u32;
        t = ext_081d1588(0x116, 3, 1, v3);
        t
    }
}
