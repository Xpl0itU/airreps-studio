//! S865 stock function at 0x081fb48a — Rust port (Task IR2)
//! of the Task IJ4 readability rewrite in
//! `src/app/081f/app_fn_081fb48a.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR2 / adjudication-ir2.json).

#![no_std]

extern "C" {
    fn ext_081fb1d0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb302(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb374(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb3e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb402(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb43a(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb462(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fb482(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081fb48a(words: u32, fwd1: u32, fwd2: u32, seed_ptr: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the chain binds each
    // ext_ name to the stock callee; this block is the
    // unsafe boundary, mirroring the C's access mix.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        // Sign-extended byte loaded from the seed pointer.
        let s8 = core::ptr::read_volatile(seed_ptr as *const i8) as i32 as u32;
        let f928 = frame_addr.wrapping_add(920).wrapping_add(0x08);
        let f948 = frame_addr.wrapping_add(920).wrapping_add(0x28);
        let nxt = seed_ptr.wrapping_add(0x04);
        let slot = bp.add(920) as *mut u32;
        let v = ext_081fb302(fwd2, s8, fwd2, seed_ptr);
        if v != 0 {
            return v;
        }
        ext_081fb482(f928, fwd1, seed_ptr, seed_ptr);
        ext_081fb462(f948, words, f928, seed_ptr);
        ext_081fb482(f928, f928, seed_ptr, seed_ptr);
        ext_081fb462(fwd1, fwd1, fwd2, seed_ptr);
        ext_081fb482(fwd2, fwd2, seed_ptr, seed_ptr);
        core::ptr::write_volatile(slot, s8);
        ext_081fb402(words, words, fwd2, nxt);
        core::ptr::write_volatile(slot, s8);
        ext_081fb402(fwd2, fwd2, fwd2, nxt);
        core::ptr::write_volatile(slot, s8);
        ext_081fb43a(fwd2, words, fwd2, nxt);
        ext_081fb462(words, words, fwd2, seed_ptr);
        core::ptr::write_volatile(slot, s8);
        ext_081fb402(fwd2, words, words, nxt);
        core::ptr::write_volatile(slot, s8);
        ext_081fb402(words, words, fwd2, nxt);
        let top = core::ptr::read_volatile(words as *const u32);
        let v3c;
        if ((top << 0x1F) as i32) < 0 {
            ext_081fb1d0(words, words, nxt, s8);
            let t = ext_081fb3e8(words, s8, nxt, s8);
            let idx = s8.wrapping_add(0x40000000).wrapping_sub(0x01);
            let cell = words.wrapping_add(idx << 2) as *mut u32;
            let wv = core::ptr::read_volatile(cell);
            core::ptr::write_volatile(cell, wv | (t << 31));
            v3c = idx;
        } else {
            ext_081fb3e8(words, s8, fwd2, top << 0x1F);
            v3c = top << 0x1F;
        }
        ext_081fb482(fwd2, words, seed_ptr, v3c);
        core::ptr::write_volatile(slot, s8);
        ext_081fb43a(fwd2, fwd2, f948, nxt);
        core::ptr::write_volatile(slot, s8);
        ext_081fb43a(fwd2, fwd2, f948, nxt);
        core::ptr::write_volatile(slot, s8);
        ext_081fb43a(f948, f948, fwd2, nxt);
        ext_081fb462(words, words, f948, seed_ptr);
        core::ptr::write_volatile(slot, s8);
        ext_081fb43a(f928, words, f928, nxt);
        ext_081fb374(words, fwd2, s8, nxt);
        ext_081fb374(fwd2, fwd1, s8, nxt);
        ext_081fb374(fwd1, f928, s8, nxt)
    }
}
