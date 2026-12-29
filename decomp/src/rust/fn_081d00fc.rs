//! S865 stock function at 0x081d00fc — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/081d/app_fn_081d00fc.c` (gen_band render,
//! promoted Task NC1B). Idiom standard v2; proof via
//! fw_opt_driver_rs.py (see RESULTS-NC2A).
//!
//! Understanding: partial — the handler-exit helper:
//! under a critical section it clears the channel
//! bit (1 << (channel & 0xFF), ARM shift semantics)
//! in the word at 0xA2210000. A channel with any of
//! the 0xE0 bits set is rejected up front with ~3.
//! The
//! critical-section enter callee receives a pointer
//! to a stack cell initialised with the second
//! argument (the render's frame slot +1004); the
//! exit callee receives the cell's post-enter
//! contents, the second argument, the word address
//! and the word value read. The masked channel
//! field (a0 & 0xE0) is returned.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{arm_lsl, read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_08309fb0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a390(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const CHANNEL_WORD: u32 = 0xA2210000;

#[no_mangle]
pub extern "C" fn fn_081d00fc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let masked = a0 & 0xE0;
    if masked != 0 {
        return 0xFFFF_FFFC;
    }
    // The one stack cell the render's frame carries
    // into the callees: written with a1 before the
    // enter call, read back after it. The pointer is
    // passed to the enter callee only; no reference
    // to the cell is formed.
    let mut cell: u32 = a1;
    let cell_ptr = &mut cell as *mut u32;
    unsafe { ext_08309fb0(cell_ptr as u32, a1, a2, a3) };
    let current = read_word(CHANNEL_WORD);
    let updated = current & !arm_lsl(1, a0 & 0xFF);
    write_word(CHANNEL_WORD, updated);
    unsafe { ext_0830a390(cell, a1, CHANNEL_WORD, current) };
    masked
}
