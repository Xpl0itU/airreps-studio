//! S865 stock function at 0x082b4a98 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/get_buffer_fill_tail_fields__082b4a98.c`
//! (entry renamed by Task IS). Behaviour transcribed
//! statement by statement; proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR4 /
//! adjudication-ir4.json).
//!
//! Understanding: full (mechanics) — obtains a buffer
//! from the allocator callee, computes its tail at
//! base + 2 + leading halfword, and fills the tail
//! fields from the caller's struct: the second
//! argument's byte at +1, the halfword reached by
//! double indirection through the struct's +424 word
//! at +2, and the struct's bytes at +273/+274 at
//! +4/+5, then forwards through the submit callee.

#![no_std]

extern "C" {
    fn ext_082abf16(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082af3ec(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn get_buffer_fill_tail_fields__082b4a98(
    a0: u32,
    a1: u32,
    a2: u32,
    a3: u32,
) -> u32 {
    // FFI calls and volatile accesses over the
    // obtained buffer and the caller's struct: the
    // unsafe boundary (raw addresses of unprovable
    // extent).
    unsafe {
        let buf = ext_082abf16(6, 0x0C, a2, a3);
        if buf == 0 {
            return 0;
        }
        let len = core::ptr::read_volatile(buf as *const u16) as u32;
        let tail = (buf + 2 + len) as *mut u8;
        let obj = a0 as *const u8;
        core::ptr::write_volatile(tail.add(1), a1 as u8);
        let inner = core::ptr::read_volatile(obj.add(424) as *const u32);
        let value = core::ptr::read_volatile(inner as *const u16);
        core::ptr::write_volatile(tail.add(2) as *mut u16, value);
        let b273 = core::ptr::read_volatile(obj.add(273));
        core::ptr::write_volatile(tail.add(4), b273);
        let b274 = core::ptr::read_volatile(obj.add(274));
        core::ptr::write_volatile(tail.add(5), b274);
        ext_082af3ec(buf, a0, b274 as u32, buf + 2 + len);
        1
    }
}
