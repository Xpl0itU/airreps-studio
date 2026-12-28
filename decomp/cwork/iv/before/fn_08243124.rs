//! S865 stock function at 0x08243124 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0824/app_fn_08243124.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_08242f58(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08242f66(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08243124(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // the word at buffer + 4 is the callees' slot
    // argument, and its low byte is merged and rewritten
    // between the two calls with the C's plain accesses.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write_volatile(bp.add(4) as *mut u32, a1);
        let slot = (bp as u32).wrapping_add(4);
        let v = ext_08242f58(a0, 0x11, slot, 1);
        if v != 0 {
            return v;
        }
        let cur = core::ptr::read(bp.add(4) as *const u8) as u32;
        let nb = (cur & !0x0Fu32) | (a1 & 0x0F);
        core::ptr::write(bp.add(4) as *mut u8, nb as u8);
        ext_08242f66(a0, 0x11, slot, 1)
    }
}
