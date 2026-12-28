//! S865 stock function at 0x0833fa28 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0833/app_fn_0833fa28.c`.
//!
//! What it does (traced from the body): stores 1 at
//! offset 20 of the block pointed to by the word at
//! 0x14206DA8; when the gate word at 0x1422F668 is
//! non-zero it is cleared and the tail helper is called
//! (its result returned) — the discarded load of the
//! word at 0x14206DA0 before the tail call is the C's own
//! and is kept. With the gate word zero, returns
//! `passthrough`.

#![no_std]

extern "C" {
    fn ext_0833f950(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0833fa28(passthrough: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI call and volatile accesses: the unsafe boundary.
    unsafe {
        let block = core::ptr::read_volatile(0x14206DA8 as *const u32);
        core::ptr::write_volatile(block.wrapping_add(20) as *mut u32, 1);
        let gate = core::ptr::read_volatile(0x1422F668 as *const u32);
        if gate == 0 {
            return passthrough;
        }
        core::ptr::write_volatile(0x1422F668 as *mut u32, 0);
        let _discarded = core::ptr::read_volatile(0x14206DA0 as *const u32);
        ext_0833f950(0x3E8, 1, 1, 0x14206DA0)
    }
}
