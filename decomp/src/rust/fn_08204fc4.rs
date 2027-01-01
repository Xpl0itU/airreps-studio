//! S865 stock function at 0x08204fc4 — Rust port (Task
//! IR8) of the Task IJ4 readability rewrite in
//! `src/app/0820/app_fn_08204fc4.c`. Written to the Task
//! IX idiom standard v2: the two flag bytes are read
//! and written through the shared JD volatile helpers,
//! each FFI call in its own unsafe block, control flow
//! in safe code. The `flag` local is the byte's value
//! as read on entry (0 on every path that continues
//! past the gate) and is passed to the init calls
//! exactly as the C passes it. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: partial — the mechanics are traced (a
//! one-time initialisation guarded by the flag byte at
//! 0x14232515: while set, the entry only logs and
//! returns the log result with the fourth argument;
//! while clear, it sets the flag and runs a fixed init
//! chain, with a second one-time block guarded by the
//! byte at 0x14232560, and returns 0x13), but the
//! initialisation's meaning is not established, so the
//! entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::{read_byte, write_byte};

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd440(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08203ef0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082041ac(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08204cf8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08204ea8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0820c1fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fa474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const FLAG: u32 = 0x14232515;
const FLAG2: u32 = 0x14232560;

#[no_mangle]
pub extern "C" fn fn_08204fc4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let flag = read_byte(FLAG);
    if flag != 0 {
        return unsafe { ext_08309260(0x08338C6C, 0x06064F43, 0, a3) };
    }
    write_byte(FLAG, 1);
    let u = unsafe { ext_082041ac(a0, a1, a2, a3) };
    unsafe { ext_08203ef0(u, a1, a2, a3) };
    unsafe { ext_08309260(0x08338C6C, 0x06064F8F, flag, a3) };
    unsafe { ext_0820c1fc(0x1423251C, flag, 0x0000000F, a3) };
    unsafe { ext_0820c1fc(0x1423252B, flag, 0x0000000F, a3) };
    unsafe { ext_0820c1fc(0x1423253A, flag, 0x0000000F, a3) };
    unsafe { ext_0820c1fc(0x14232549, flag, 0x0000000F, a3) };
    unsafe { ext_081fd440(0x00000009, flag, 0x08205369, a3) };
    unsafe { ext_081fd440(0x00000007, flag, 0x08203E6D, a3) };
    let z = unsafe { ext_081fd440(flag, 0x00000210, 0x0820548D, a3) };
    let f2 = read_byte(FLAG2);
    if f2 == 0 {
        write_byte(FLAG2, 1);
        let y = unsafe { ext_08204ea8(z, 0x00000210, f2, FLAG2) };
        unsafe { ext_08204cf8(y, 0x00000210, f2, FLAG2) };
    }
    // P1-L5A: stock exits by tail call to 0x81fa474 with
    // r0 = 0x13, r1 = 0x14207088 (r2/r3 dead at the target;
    // r3 carries restored entry a3 in stock).
    unsafe { ext_081fa474(0x00000013, 0x14207088, a2, a3) }
}
