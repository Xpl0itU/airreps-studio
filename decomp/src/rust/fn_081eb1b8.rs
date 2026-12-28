//! S865 stock function at 0x081eb1b8 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081e/app_fn_081eb1b8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_083056a8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081eb1b8(a0: u32, _a1: u32, _a2: u32, a3: u32) -> u32 {
    // FFI calls and volatile halfword reads: the unsafe
    // boundary.
    unsafe {
        if a0 == 0 {
            ext_08309260(0x08338DD8, 0x0601F6C7, 0, a3);
            return 0;
        }
        let mut acc: u32 = 0;
        let mut ptr: u32 = 0x1423095C;
        let mut i: u32 = 0;
        loop {
            if i == 4 {
                ext_08309260(0x08338DD8, 0x0601F769, 1, acc);
                return acc;
            }
            ext_08309260(0x08338DD8, 0x0601F719, 1, i);
            let h = (core::ptr::read_volatile((ptr as *mut u8).add(4) as *const u16) as u32)
                .wrapping_sub(1) & 0xFFFF;
            if h <= 0xFFFD {
                let t = ext_083056a8(ptr.wrapping_add(8), a0, 6, h);
                if t == 0 {
                    acc = acc.wrapping_add(7) & 0xFF;
                }
            }
            ptr = ptr.wrapping_add(0x1C);
            i = i.wrapping_add(1);
        }
    }
}
