//! S865 stock function at 0x082d890c — Rust port (Task IR2),
//! refactored under Task IV batch 2. Original: the Task IJ4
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

#[no_mangle]
pub extern "C" fn fn_082d890c(rec: u32, target: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile halfword reads through the caller's record:
    // the unsafe boundary, mirroring the C.
    let (x, y) = unsafe {
        (
            core::ptr::read_volatile(rec.wrapping_add(20) as *const u16) as u32,
            core::ptr::read_volatile(rec.wrapping_add(38) as *const u16) as u32,
        )
    };
    let diff_x = ((x.wrapping_sub(target) << 16) as i32) >> 16;
    let diff_y = ((y.wrapping_sub(target) << 16) as i32) >> 16;
    let mut abs_x = (if diff_x < 0 { -diff_x } else { diff_x }) as u32 & 0xFFFF;
    let mut abs_y = (if diff_y < 0 { -diff_y } else { diff_y }) as u32 & 0xFFFF;
    if abs_x == 0 {
        // Volatile read of the +16 substitute halfword: the
        // unsafe boundary.
        abs_x = unsafe { core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) } as u32;
    }
    if abs_y == 0 {
        // Volatile read of the +34 substitute halfword: the
        // unsafe boundary.
        abs_y = unsafe { core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) } as u32;
    }
    let smaller = if abs_y >= abs_x { abs_x } else { abs_y };
    // Volatile field advances in the record, per the
    // comparison arm: the unsafe boundary.
    unsafe {
        if x == y {
            let step16 = core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) as u32;
            core::ptr::write_volatile(rec.wrapping_add(20) as *mut u16, (step16 + x) as u16);
            let step34 = core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) as u32;
            core::ptr::write_volatile(rec.wrapping_add(38) as *mut u16, (x + step34) as u16);
        } else if x < y {
            let step16 = core::ptr::read_volatile(rec.wrapping_add(16) as *const u16) as u32;
            core::ptr::write_volatile(rec.wrapping_add(20) as *mut u16, (x + step16) as u16);
        } else {
            let step34 = core::ptr::read_volatile(rec.wrapping_add(34) as *const u16) as u32;
            core::ptr::write_volatile(rec.wrapping_add(38) as *mut u16, (y + step34) as u16);
        }
        let first = core::ptr::read_volatile(rec as *const u8);
        core::ptr::write_volatile(rec as *mut u8, first & !0x06);
    }
    smaller
}
