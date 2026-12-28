//! S865 stock function at 0x082d890c — Rust port (Task IR2),
//! refactored under Task IV batch 2 to idiom standard v2
//! (docs/rust-idiom-standard.md). Original: the Task IJ4
//! readability rewrite in `src/app/082d/app_fn_082d890c.c`.
//!
//! What it does (traced from the body): compares the
//! record's halfwords at +20 and +38 against the target
//! (second argument). The signed 16-bit differences are
//! absolutised; a zero absolute difference is replaced by
//! the halfword at +16 (for +20) or +34 (for +38), and the
//! smaller of the two is returned. The smaller side's
//! field is then advanced in place: on a tie both fields
//! (+20 by the +16 halfword, +38 by the +34 halfword), on
//! x < y only +20, otherwise only +38. Finally the record's
//! first byte is masked with !0x06. Arguments 2 and 3 are
//! unused. All accesses are volatile, as in the C.

#![no_std]

// Scoped volatile helpers: one raw operation each,
// mirroring the C's accesses through the caller's record.
#[inline(always)]
fn read_halfword(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

#[inline(always)]
fn write_halfword(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u16, value as u16) }
}

#[inline(always)]
fn read_byte(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

#[inline(always)]
fn write_byte(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value as u8) }
}

#[no_mangle]
pub extern "C" fn fn_082d890c(rec: u32, target: u32, _unused2: u32, _unused3: u32) -> u32 {
    let x = read_halfword(rec.wrapping_add(20));
    let y = read_halfword(rec.wrapping_add(38));
    let diff_x = ((x.wrapping_sub(target) << 16) as i32) >> 16;
    let diff_y = ((y.wrapping_sub(target) << 16) as i32) >> 16;
    let mut abs_x = (if diff_x < 0 { -diff_x } else { diff_x }) as u32 & 0xFFFF;
    let mut abs_y = (if diff_y < 0 { -diff_y } else { diff_y }) as u32 & 0xFFFF;
    if abs_x == 0 {
        abs_x = read_halfword(rec.wrapping_add(16));
    }
    if abs_y == 0 {
        abs_y = read_halfword(rec.wrapping_add(34));
    }
    let smaller = if abs_y >= abs_x { abs_x } else { abs_y };
    if x == y {
        let step16 = read_halfword(rec.wrapping_add(16));
        write_halfword(rec.wrapping_add(20), step16 + x);
        let step34 = read_halfword(rec.wrapping_add(34));
        write_halfword(rec.wrapping_add(38), x + step34);
    } else if x < y {
        let step16 = read_halfword(rec.wrapping_add(16));
        write_halfword(rec.wrapping_add(20), x + step16);
    } else {
        let step34 = read_halfword(rec.wrapping_add(34));
        write_halfword(rec.wrapping_add(38), y + step34);
    }
    let first = read_byte(rec);
    write_byte(rec, first & !0x06);
    smaller
}
