//! S865 stock function at 0x08346da8 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_08346da8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the body reads the running counter
//! word and total halfword from the fixed register block
//! at 0xB0010000, adds the two arguments, applies the
//! total's 0x9C4 wrap (carrying 4 into the word), and
//! writes the updated pair plus a flag word back to the
//! block at 0xB0000000.

#![no_std]

#[no_mangle]
pub extern "C" fn update_counter__08346da8(word_add: u32, frac_add: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the fixed register block:
    // the unsafe boundary, in the C's exact order.
    unsafe {
        let rd = 0xB0010000u32 as *mut u8;
        let wr = 0xB0000000u32 as *mut u8;
        let mut sum = core::ptr::read_volatile(rd.add(260) as *const u32).wrapping_add(word_add);
        let mut tot = (core::ptr::read_volatile(rd.add(264) as *const u16) as u32)
            .wrapping_add(frac_add as u16 as u32);
        let over = tot > 0x9C3;
        if over {
            sum = sum.wrapping_add(4);
        }
        core::ptr::write_volatile(wr.add(260) as *mut u32, sum & !3);
        if over {
            tot = tot.wrapping_sub(0x9C4);
        }
        core::ptr::write_volatile(wr.add(264) as *mut u32, tot);
        core::ptr::write_volatile(wr.add(268) as *mut u32, 1);
        word_add
    }
}
