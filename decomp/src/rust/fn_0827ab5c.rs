//! S865 stock function at 0x0827ab5c — Rust port (Task IR5)
//! of the Task IJ3 readability rewrite in
//! `src/app/0827/app_fn_0827ab5c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json).
//!
//! Understanding: partial — the mechanics are fully traced
//! (null arguments raise assert-style log calls but
//! execution continues into the reads, exactly as the C
//! renders it; a counter byte at the record's +30 — the
//! record reached through a0 + 12 — is incremented modulo
//! 256 and mirrored at a0 + 31, and an eight-byte packet
//! is built in the frame (tag byte 2, the counter,
//! halfword 4, and a1) and handed to the final callee
//! with the record pointer), but what the packet or the
//! counter represents is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0827aa78(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0827ab5c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    // The C's 2048-byte frame; only raw-pointer accesses
    // below touch it, exactly as the C does.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses to the frame packet
    // and the caller objects: the unsafe boundary (caller
    // buffers — the null cases are read through, as in
    // the C; the frame is the chain's frame model). Only
    // the first 1024 bytes of the frame are zeroed, as in
    // the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        if a0 == 0 {
            ext_081fc7fc(0, 0x060DA4B5u32.wrapping_add(0x4A), 0x060DA4B5, 0x2F3);
        }
        if a1 == 0 {
            ext_081fc7fc(0, 0x060DA519u32.wrapping_add(0x4A), 0x060DA519, 0x2F4);
        }
        let rec = core::ptr::read_volatile(a0.wrapping_add(12) as *const u32);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a1);
        core::ptr::write_volatile(bp.add(1000) as *mut u8, 2);
        let cnt = (core::ptr::read_volatile(rec.wrapping_add(30) as *const u8) as u32)
            .wrapping_add(1)
            & 0xFF;
        core::ptr::write_volatile(rec.wrapping_add(30) as *mut u8, cnt as u8);
        core::ptr::write_volatile(bp.add(1002) as *mut u16, 4);
        let ptr = core::ptr::read_volatile(a0.wrapping_add(12) as *const u32);
        core::ptr::write_volatile(a0.wrapping_add(31) as *mut u8, cnt as u8);
        core::ptr::write_volatile(bp.add(1001) as *mut u8, cnt as u8);
        ext_0827aa78(ptr, (bp as u32).wrapping_add(1000), 0x0827C7E9, cnt)
    }
}
