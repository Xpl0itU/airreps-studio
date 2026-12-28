//! S865 stock function at 0x082abfe4 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082a/get_buffer_write_header__082abfe4.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — obtains a buffer
//! from the allocator callee and stamps its write
//! header: length halfword 0x0C, bytes 9 and 3 at
//! +12/+13, the first argument's byte at +14 and the
//! second argument's halfword at +15. A failed
//! allocation returns zero untouched.

#![no_std]

extern "C" {
    fn ext_08309bb0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_buffer_write_header__082abfe4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI call and volatile accesses over the obtained
    // buffer: the unsafe boundary (a raw address of
    // unprovable extent).
    unsafe {
        let buf = ext_08309bb0(0x11, 2, a2, a3);
        if buf == 0 {
            return 0;
        }
        let b = buf as *mut u8;
        core::ptr::write_volatile(b as *mut u16, 0x0C);
        core::ptr::write_volatile(b.add(12), 9);
        core::ptr::write_volatile(b.add(13), 3);
        core::ptr::write_volatile(b.add(14), a0 as u8);
        core::ptr::write_volatile(b.add(15) as *mut u16, a1 as u16);
        buf
    }
}
