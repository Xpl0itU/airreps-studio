//! S865 stock function at 0x08346da8 — Rust port (Task IR4)
//! of the Task IJ4 readability rewrite in
//! `src/app/0834/app_fn_08346da8.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped volatile
//! helpers with named offsets, arithmetic in safe code).
//!
//! Name evidence: the body reads the running counter
//! word and total halfword from the fixed register block
//! at 0xB0010000, adds the two arguments, applies the
//! total's 0x9C4 wrap (carrying 4 into the word), and
//! writes the updated pair plus a flag word back to the
//! block at 0xB0000000.

#![no_std]

/// Read-side register block.
const RD_BLOCK: u32 = 0xB0010000;
/// Write-side register block.
const WR_BLOCK: u32 = 0xB0000000;
// Block offsets: the counter word at +260, the total
// at +264, the flag word at +268.
const WORD_260: u32 = 260;
const TOTAL_264: u32 = 264;
const FLAG_268: u32 = 268;

/// Volatile word read at a raw address (the fixed
/// register blocks are raw addresses, never
/// references).
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u16 {
    unsafe { core::ptr::read_volatile(addr as *const u16) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn update_counter__08346da8(word_add: u32, frac_add: u32, _a2: u32, _a3: u32) -> u32 {
    // Accesses in the C's exact order.
    let mut sum = read_u32(RD_BLOCK + WORD_260).wrapping_add(word_add);
    let mut tot = (read_u16(RD_BLOCK + TOTAL_264) as u32).wrapping_add(frac_add as u16 as u32);
    let over = tot > 0x9C3;
    if over {
        sum = sum.wrapping_add(4);
    }
    write_u32(WR_BLOCK + WORD_260, sum & !3);
    if over {
        tot = tot.wrapping_sub(0x9C4);
    }
    write_u32(WR_BLOCK + TOTAL_264, tot);
    write_u32(WR_BLOCK + FLAG_268, 1);
    word_add
}
