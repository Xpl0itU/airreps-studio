//! S865 stock function at 0x082e6840 — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/082e/app_fn_082e6840.c`.
//!
//! What it does (traced from the body): copies a word and
//! a halfword from src to dst, masking the word's low two
//! bits off in the copy. If those low bits are zero, or
//! the halfword is nonzero, it returns the low bits. On
//! the remaining path it derives a scaled value from the
//! low bits, optionally (mode == 1) reducing it modulo
//! 0x04E2 with the C's signed division and returning
//! 0x04E2 instead, stores the result over the halfword at
//! dst + 4, and returns it. The fourth argument is unused.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082e6840(src: u32, dst: u32, mode: u32, _unused3: u32) -> u32 {
    // Volatile read of the caller's source word: the
    // unsafe boundary, as in the C.
    let word = unsafe { core::ptr::read_volatile(src as *const u32) };
    // Volatile store of the masked word through the
    // caller's pointer: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(dst as *mut u32, word & !0x03);
    }
    // Volatile halfword copy through the caller's
    // pointers: the unsafe boundary.
    let halfword = unsafe { core::ptr::read_volatile(src.wrapping_add(4) as *const u16) } as u32;
    unsafe {
        core::ptr::write_volatile(dst.wrapping_add(4) as *mut u16, halfword as u16);
    }
    let low_bits = word & 0x03;
    if low_bits == 0 || halfword != 0 {
        return low_bits;
    }
    let mut scaled = (low_bits.wrapping_mul(0x0271)) >> 1;
    let mut result = low_bits;
    if mode == 1 {
        scaled = scaled.wrapping_add(0x0271);
        result = 0x04E2;
        // The C's division here is signed; both operands
        // are positive on this path, and the signed form
        // is kept verbatim.
        scaled = scaled.wrapping_sub(0x04E2u32.wrapping_mul(((scaled as i32) / (0x04E2 as i32)) as u32));
    }
    // Volatile store of the derived halfword through the
    // caller's pointer: the unsafe boundary.
    unsafe {
        core::ptr::write_volatile(dst.wrapping_add(4) as *mut u16, scaled as u16);
    }
    result
}
