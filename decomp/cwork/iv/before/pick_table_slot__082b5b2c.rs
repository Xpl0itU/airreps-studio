//! S865 stock function at 0x082b5b2c — Rust port (Task IR3)
//! of the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b5b2c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_082afdf8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pick_table_slot__082b5b2c(a0: u32, a1: u32, _a2: u32, _a3: u32) -> u32 {
    const BASE: u32 = 0x14242404;
    // FFI call and volatile accesses: the unsafe boundary.
    // The slot pointer is returned, as in the C.
    unsafe {
        let slot: u32;
        let tag: u32;
        if (core::ptr::read_volatile((BASE + 1048) as *const u8) as u32) & 1 == 0 {
            slot = BASE + 0x418;
            tag = 0;
        } else {
            if (core::ptr::read_volatile((BASE + 1168) as *const u8) as u32) & 1 != 0 {
                return 0;
            }
            slot = BASE + 0x490;
            tag = 1;
        }
        let c = core::ptr::read_volatile(slot as *const u8) as u32;
        core::ptr::write_volatile(slot.wrapping_add(1) as *mut u8, a0 as u8);
        let set = c | 1;
        core::ptr::write_volatile(slot as *mut u8, set as u8);
        core::ptr::write_volatile(slot.wrapping_add(2) as *mut u8, tag as u8);
        let u = ext_082afdf8(a0, a1, set, tag);
        core::ptr::write_volatile(slot.wrapping_add(3) as *mut u8, u as u8);
        slot
    }
}
