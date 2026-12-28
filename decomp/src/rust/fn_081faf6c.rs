//! S865 stock function at 0x081faf6c — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081faf6c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_081fa5d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081faf6c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // The C's 2048-byte frame; the record at frame + 988
    // is filled from the constant table and passed to
    // the final callee.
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
        let s = ext_081fa5d4(a0, a1, a2, a3);
        let state = core::ptr::read_volatile(0x142313C0 as *const u32);
        if state != 0 {
            return s;
        }
        let rec = frame_addr.wrapping_add(984).wrapping_add(4);
        let rp = rec as *mut u8;
        let tab = 0x0830A5A0u32 as *mut u8;
        let v = core::ptr::read_volatile(tab as *const u32);
        core::ptr::write_volatile(rp as *mut u32, v);
        let v = core::ptr::read_volatile(tab.add(4) as *const u32);
        core::ptr::write_volatile(rp.add(4) as *mut u32, v);
        let v = core::ptr::read_volatile(tab.add(8) as *const u32);
        core::ptr::write_volatile(rp.add(8) as *mut u32, v);
        let v = core::ptr::read_volatile(tab.add(12) as *const u32);
        core::ptr::write_volatile(rp.add(12) as *mut u32, v);
        let w4 = core::ptr::read_volatile(tab.add(16) as *const u32);
        core::ptr::write_volatile(rp.add(16) as *mut u32, w4);
        ext_08309de0(0x142313B0, rec, 0x14, w4)
    }
}
