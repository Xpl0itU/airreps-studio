//! S865 stock function at 0x08239030 — Rust port (Task
//! NC2-A) of the C source of record in
//! `src/app/0823/app_fn_08239030.c` (gen_band render).
//! Idiom standard v2; proof via fw_opt_driver_rs.py
//! (see RESULTS-NC2A).
//!
//! Understanding: partial — it creates the
//! 'audio_codec_task' RTOS task. When the handle
//! word at 0x14235D54 is zero, it allocates through
//! the first callee (0x14, 8, 0, a3), stores the
//! result as the handle, zeroes the three words of
//! the task block at 0x14235D58 (stores in the
//! order +8, +0, +4) and creates the task through
//! the second callee (entry 0x082391B1, name string
//! 0x083157BC, stack 0x280, 0). It then takes the
//! first zero slot among the block's three words:
//! the first argument is stored into that slot and
//! the second argument into the matching word of
//! the table at 0x14235D48, returning 0; when all
//! three slots are taken it returns -1.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_word, write_word};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_083093b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a160(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const HANDLE_WORD: u32 = 0x14235D54;
const TASK_BLOCK: u32 = 0x14235D58;
const SLOT_TABLE: u32 = 0x14235D48;

#[no_mangle]
pub extern "C" fn fn_08239030(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let prev = read_word(HANDLE_WORD);
    if prev == 0 {
        let handle = unsafe { ext_083093b0(0x14, 8, prev, a3) };
        write_word(HANDLE_WORD, handle);
        write_word(TASK_BLOCK + 8, prev);
        write_word(TASK_BLOCK, prev);
        write_word(TASK_BLOCK + 4, prev);
        unsafe { ext_0830a160(0x082391B1, 0x083157BC, 0x280, prev) };
    }
    let slot = if read_word(TASK_BLOCK) == 0 {
        0
    } else if read_word(TASK_BLOCK + 4) == 0 {
        1
    } else if read_word(TASK_BLOCK + 8) == 0 {
        2
    } else {
        return 0xFFFF_FFFF;
    };
    write_word(TASK_BLOCK + (slot << 2), a0);
    write_word(SLOT_TABLE + (slot << 2), a1);
    0
}
