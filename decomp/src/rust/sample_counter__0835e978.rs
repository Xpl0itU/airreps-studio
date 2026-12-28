//! S865 stock function at 0x0835e978 — Rust port (Task IR4)
//! of the Task IJ3 readability rewrite in
//! `src/app/0835/app_fn_0835e978.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
//!
//! Name evidence: the head loop polls the counter word
//! at the fixed block 0xB0010000 + 268 until two
//! consecutive reads agree (the C header's stability
//! poll), then combines the sampled pair with the first
//! argument under the same 0x9C4 wrap its sibling
//! update applies, and writes the sampled base and
//! value to the out pointer and back to the block.

#![no_std]

#[no_mangle]
pub extern "C" fn sample_counter__0835e978(a0: u32, out: u32, _a2: u32, _a3: u32) -> u32 {
    // Volatile accesses over the fixed register block
    // and the caller-supplied out record: the unsafe
    // boundary.
    unsafe {
        let m = 0xB0010000u32 as *mut u8;
        let mut w1;
        let mut h;
        loop {
            w1 = core::ptr::read_volatile(m.add(268) as *const u32);
            h = core::ptr::read_volatile(m.add(272) as *const u16) as u32;
            if core::ptr::read_volatile(m.add(268) as *const u32) == w1 {
                break;
            }
        }
        let mut base = w1;
        let mut v = a0.wrapping_add(h & 0xFFFF) & 0xFFFF;
        if v > 0x9C3 {
            v = v.wrapping_sub(0x9C4) & 0xFFFF;
            base = base.wrapping_add(4);
        }
        if out != 0 {
            core::ptr::write_volatile(out as *mut u32, base);
            core::ptr::write_volatile((out as *mut u8).add(4) as *mut u16, v as u16);
        }
        core::ptr::write_volatile(m.add(804) as *mut u32, base);
        core::ptr::write_volatile(m.add(808) as *mut u32, v);
        v
    }
}
