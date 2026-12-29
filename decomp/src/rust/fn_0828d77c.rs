//! S865 stock function at 0x0828d77c — Rust port (Task NC2-B)
//! of the C source of record in
//! `src/app/0828/app_fn_0828d77c.c`.
//! Written to the Task IX idiom standard v2: memory
//! access through the shared JD volatile helpers, each
//! FFI call in its own unsafe block, control flow in
//! safe code. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see
//! RESULTS-NC2B / adjudication-nc2b.json).
//!
//! Understanding: partial — A2DP stream alloc wrapper as rendered: walks the counted entries at the argument (count word at +0, cursor word at +4 stepping 0x12 per entry), allocating a stream block per entry through 0x0828D724, storing the cursor at the block's +8 and linking through 0x08281EA4, with 0x0828E2E8 called per entry; when the count is exhausted (or an allocation fails) it finishes through 0x0828E328, 0x0828F154 and 0x0828F16C and returns the argument's +14 halfword. Register-faithful: the second and third argument registers are carried across iterations exactly as the render carries them.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, read_halfword_wide, read_word, write_word};

extern "C" {
    fn ext_08281ea4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828d724(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e2e8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828e328(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f154(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0828f16c(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_0828d77c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut r1 = a1;
    let mut r2 = a2;
    let r3 = a3;
    let mut remaining = read_word(a0);
    let mut cursor = read_word(a0 + 4);
    let mut link: u32 = 0;
    let mut last: u32 = 0;
    loop {
        if remaining != 0 {
            // SAFETY: FFI call to the chain-bound callee.
            let alloc = unsafe { ext_0828d724(6, 0xC, r2, r3) };
            last = alloc;
            if alloc != 0 {
                write_word(alloc + 8, cursor);
                if link != 0 {
                    r1 = alloc;
                    r2 = 1;
                    // SAFETY: FFI call to the chain-bound callee.
                    unsafe { ext_08281ea4(link, r1, r2, r3) };
                    last = link;
                }
                let flag = read_byte(cursor + 1);
                // SAFETY: FFI call to the chain-bound callee.
                unsafe { ext_0828e2e8(flag, r1, r2, r3) };
                cursor = cursor.wrapping_add(0x12);
                remaining = remaining.wrapping_sub(1);
                link = last;
                continue;
            }
        }
        r1 = read_halfword_wide(a0 + 12);
        let head = read_halfword_wide(a0 + 10);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828e328(head, r1, r2, r3) };
        let word = read_word(a0);
        r1 = link;
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828f154(word, r1, r2, r3) };
        let hw = read_halfword_wide(a0 + 8);
        // SAFETY: FFI call to the chain-bound callee.
        unsafe { ext_0828f16c(hw, r1, r2, r3) };
        return read_halfword_wide(a0 + 14);
    }
}
