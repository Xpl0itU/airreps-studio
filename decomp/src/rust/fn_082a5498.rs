//! S865 stock function at 0x082a5498 — Rust port (Task
//! IR9) of the Task IJ3 readability rewrite in
//! `src/app/082a/app_fn_082a5498.c`. Written to the Task
//! IX idiom standard v2: the fixed byte clears go
//! through the shared JD volatile helpers, each FFI
//! call in its own unsafe block, control flow in safe
//! code. The two probe calls take the argument triple
//! the earlier flow leaves in the render's registers,
//! tracked here as c1/c2/c3, exactly as the rewrite
//! tracks them. The function returns the first call's
//! result on every path. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR9 /
//! adjudication-ir9.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a first callee's nonzero result returns at once
//! after seven fixed flag bytes are cleared; otherwise
//! a three-callee chain resolves against the fixed
//! cell 0x142423EF, a hit is logged, and two probe
//! calls over the tracked triple decide whether a
//! final log call runs), but the record's meaning is
//! not established, so the entry keeps its fn_ name.

#![no_std]

#[path = "shared/mod.rs"]
mod shared;

use shared::write_byte;

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08298dcc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08298de4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cfa94(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cfd14(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

const CELL: u32 = 0x142423EF;

#[no_mangle]
pub extern "C" fn fn_082a5498(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let t = unsafe { ext_082cfd14(a0, a1, a2, a3) };
    write_byte(0x14245373, 0);
    write_byte(0x142465FD, 0);
    write_byte(0x142465CC, 0);
    write_byte(0x14242F08, 0);
    write_byte(0x142423F5, 0);
    write_byte(0x142423F3, 0);
    write_byte(CELL, 0);
    if t != 0 {
        return t;
    }
    let mut u = unsafe { ext_08309150(a0, a1, CELL, 0) };
    u = unsafe { ext_082cfa94(u, a1, CELL, 0) };
    u = unsafe { ext_08298dcc(u, a1, CELL, 0) };
    let (mut c1, mut c2, mut c3) = (a1, CELL, 0);
    if u != 0 {
        unsafe { ext_081fd344(t, 0x06059CF8, 1, u) };
        unsafe { ext_08267dd4(0x0832E881, 0x0832F0BF, 0xF4, u) };
        c1 = 0x0832F0BF;
        c2 = 0xF4;
        c3 = u;
    }
    let v = unsafe { ext_08298de4(0x142088DC, c1, c2, c3) };
    if v != 0 {
        let w = unsafe { ext_08298de4(0x14242F20, c1, c2, c3) };
        if w != 0 {
            return t;
        }
    }
    unsafe { ext_08267dd4(0x0832E881, 0x0832F0BF, 0xF9, c3) };
    t
}
