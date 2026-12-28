//! S865 stock function at 0x082431ae — Rust port (Task IR2)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_082431ae.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_082431ae(a0: u32, word_arg: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte stack buffer; the byte merge at
    // offset 4 is plain in the C and plain here, the
    // zeroing and the word store are volatile in both.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and raw buffer accesses: the unsafe
    // boundary, mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(4) as *mut u32, word_arg);
        let slot = (bp as u32).wrapping_add(4);
        let v = ext_08242f58(a0, 0x15, slot, 1);
        if v != 0 {
            return v;
        }
        let cur = core::ptr::read(bp.add(4)) as u32;
        let nb = (cur & !0x0F) | (word_arg & 0x0F);
        core::ptr::write(bp.add(4), nb as u8);
        ext_08242f66(a0, 0x15, slot, 1)
    }
}
