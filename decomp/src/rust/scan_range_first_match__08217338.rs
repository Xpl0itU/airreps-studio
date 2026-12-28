//! S865 stock function at 0x08217338 — Rust port (Task
//! IR8) of the Task IJ2 readability rewrite in
//! `src/app/0821/scan_range_first_match__08217338.c`.
//! Written to the Task IX idiom standard v2: no memory
//! access, each FFI call in its own unsafe block, the
//! scan loop in safe code. Proof is the fw-opt
//! adjudication of this source through
//! fw_opt_driver_rs.py (see RESULTS-IR8 /
//! adjudication-ir8.json).
//!
//! Understanding: full — the range from the first
//! argument to the second is probed one value at a time
//! through the callee; the first value the callee
//! accepts (returns 0 for) is logged and returned, and
//! running past the range's end logs and returns 0.

#![no_std]

// The chain binds each ext_ name to the stock callee at
// the address in its name.
extern "C" {
    fn ext_081fcb20(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn scan_range_first_match__08217338(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    let mut cur = a0;
    loop {
        if cur > a1 {
            unsafe { ext_08309260(0x08339484, 0x0607A28E, 1, 0) };
            return 0;
        }
        let v = unsafe { ext_081fcb20(cur, a1, a2, a3) };
        if v == 0 {
            unsafe { ext_08309260(0x08339484, 0x0607A28E, 1, cur) };
            return cur;
        }
        cur += 1;
    }
}
