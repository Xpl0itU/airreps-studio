//! S865 stock function at 0x0823d220 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0823/app_fn_0823d220.c`.
//!
//! What it does (traced from the body): an 8-byte local
//! buffer is passed to the fill helper (pointers to its
//! second word and to offset 3, plus `value`); the filled
//! word is stored as a byte at the fixed address
//! 0x1420768D and logged through the trace helper, whose
//! result is returned.

#![no_std]

extern "C" {
    fn ext_081d44d4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0823d220(_unused0: u32, _unused1: u32, value: u32, _unused3: u32) -> u32 {
    // The C's 8-byte buffer, 4-aligned here ([u32; 2]);
    // the callee fills its second word, read back with
    // the C's plain load.
    let mut fbuf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let bp = fbuf.as_mut_ptr() as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let base = bp as u32;
        ext_081d44d4(base.wrapping_add(4), base.wrapping_add(3), value, 0);
        let filled = core::ptr::read(bp.add(4) as *const u32);
        core::ptr::write_volatile(0x1420768D as *mut u8, filled as u8);
        ext_08309260(0x08339318, 0x0609D9DC, 1, filled & 0xFF)
    }
}
