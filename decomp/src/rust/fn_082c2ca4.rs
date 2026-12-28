//! S865 stock function at 0x082c2ca4 — Rust port (Task IR7)
//! of the Task IJ2 readability rewrite in
//! `src/app/082c/app_fn_082c2ca4.c`. Written to the Task
//! IX idiom standard v2: every volatile access goes
//! through the shared JD helpers, each source byte
//! re-read where the C re-reads it, no callees, control
//! flow in safe code. Proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR7 / adjudication-ir7.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! byte repack from the second argument's block to the
//! first's, gated on the mode byte at 0x14242EC8 being
//! 0, 1 or 2: the bytes at +3/+4/+5 are recombined from
//! adjacent source bytes' low 2 bits and high 6 bits,
//! +6/+7/+8 copy the source bytes at +8/+9/+10, and
//! the tail differs by mode — mode 0 copies the source
//! bytes at +11/+12/+13 to +12/+13/+14 and zeroes +10
//! and +11, modes 1 and 2 copy them to +11/+12/+13 and
//! zero only +10; the first argument is returned; the
//! last two arguments are unused), but the record's
//! meaning is not established, so the entry keeps its
//! fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

#[no_mangle]
pub extern "C" fn fn_082c2ca4(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mode = read_byte(0x14242EC8);
    if mode != 0 && mode != 1 && mode != 2 {
        return a0;
    }
    write_byte(a0 + 3, (((read_byte(a1 + 5) & 3) << 6) | (read_byte(a1 + 4) >> 2)) as u8);
    write_byte(a0 + 4, (((read_byte(a1 + 6) & 3) << 6) | (read_byte(a1 + 5) >> 2)) as u8);
    write_byte(a0 + 5, (((read_byte(a1 + 7) & 3) << 6) | (read_byte(a1 + 6) >> 2)) as u8);
    write_byte(a0 + 6, read_byte(a1 + 8) as u8);
    write_byte(a0 + 7, read_byte(a1 + 9) as u8);
    write_byte(a0 + 8, read_byte(a1 + 10) as u8);
    if mode == 0 {
        write_byte(a0 + 12, read_byte(a1 + 11) as u8);
        write_byte(a0 + 13, read_byte(a1 + 12) as u8);
        write_byte(a0 + 14, read_byte(a1 + 13) as u8);
        write_byte(a0 + 10, 0);
        write_byte(a0 + 11, 0);
    } else {
        write_byte(a0 + 11, read_byte(a1 + 11) as u8);
        write_byte(a0 + 12, read_byte(a1 + 12) as u8);
        write_byte(a0 + 13, read_byte(a1 + 13) as u8);
        write_byte(a0 + 10, 0);
    }
    a0
}
