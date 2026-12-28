//! S865 stock function at 0x081ce5f4 — Rust port (Task IR2)
//! of the Task IJ3 readability rewrite in
//! `src/app/081c/app_fn_081ce5f4.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081e63e0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ce5f4(a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; the two-word record at
    // frame + 1000 is passed to two callees.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary,
    // mirroring the C's access mix. The halfword store at
    // frame + 1001 is unaligned in the C and uses the
    // unaligned helper, as in the Task IR ports.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        let rec = frame_addr.wrapping_add(1000);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, 0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, 4);
        let t = ext_081e63e0(0x2045, rec, rec.wrapping_add(4), 4);
        if t != 0 {
            ext_08309260(0x08339318, 0x06002837, 0, 4);
            return 0;
        }
        core::ptr::write_unaligned(bp.add(1001) as *mut u16, (a0 & 0x1FF) as u16);
        let w = core::ptr::read_volatile(bp.add(1004) as *const u32);
        ext_081e640c(0x2045, rec, w, 4)
    }
}
