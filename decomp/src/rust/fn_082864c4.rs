//! S865 stock function at 0x082864c4 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ4
//! readability rewrite in `src/app/0828/app_fn_082864c4.c`.
//!
//! What it does (traced from the body): copies a small
//! variable-length header from src to dst. The first two
//! bytes are copied verbatim; the third byte is split —
//! its high seven bits become a halfword at dst + 2 and
//! its low bit selects whether the source pointer stored
//! at dst + 4 advances by 4 (bit clear, one more byte
//! folded into the halfword) or by 3 (bit set). A final
//! byte is copied from src + span - 1 to dst + 8. The
//! return value is 0 and the fourth argument is unused.

#![no_std]

#[no_mangle]
pub extern "C" fn fn_082864c4(dst: u32, src: u32, span: u32, _unused3: u32) -> u32 {
    // Volatile byte copy through the caller's pointers:
    // the unsafe boundary, as in the C.
    unsafe {
        let first = core::ptr::read_volatile(src as *const u8);
        core::ptr::write_volatile(dst as *mut u8, first);
        let second = core::ptr::read_volatile(src.wrapping_add(1) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(1) as *mut u8, second);
    }
    // Volatile read of the split byte through the caller's
    // pointer: the unsafe boundary.
    let split = unsafe { core::ptr::read_volatile(src.wrapping_add(2) as *const u8) } as u32;
    let mut packed = split >> 1;
    let next_src = if split & 1 == 0 {
        // Volatile read of the byte folded into the
        // halfword's top bit: the unsafe boundary.
        let extra = unsafe { core::ptr::read_volatile(src.wrapping_add(3) as *const u8) } as u32;
        packed |= extra << 7;
        src.wrapping_add(4)
    } else {
        src.wrapping_add(3)
    };
    // Unaligned-capable stores through the caller's
    // pointer, as in the C: the unsafe boundary.
    unsafe {
        core::ptr::write_unaligned(dst.wrapping_add(2) as *mut u16, packed as u16);
        core::ptr::write_unaligned(dst.wrapping_add(4) as *mut u32, next_src);
    }
    // Volatile copy of the span's last byte: the unsafe
    // boundary.
    unsafe {
        let tail = core::ptr::read_volatile(span.wrapping_add(src).wrapping_sub(1) as *const u8);
        core::ptr::write_volatile(dst.wrapping_add(8) as *mut u8, tail);
    }
    0
}
