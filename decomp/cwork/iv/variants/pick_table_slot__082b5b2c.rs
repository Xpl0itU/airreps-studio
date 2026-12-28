//! S865 stock function at 0x082b5b2c — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ4 readability rewrite in
//! `src/app/082b/app_fn_082b5b2c.c`.
//!
//! What it does (traced from the body): picks one of two
//! slots in the fixed table at 0x14242404 — slot A at
//! +0x418 when its flag byte at +1048 is even, else slot B
//! at +0x490 when its flag byte at +1168 is even, else
//! returns 0. In the chosen slot it stores the caller's
//! byte at +1, sets the flag bit at +0, stores the slot
//! tag (0 for A, 1 for B) at +2, calls the submit helper,
//! and stores its low byte at +3. Returns the slot address.

#![no_std]

extern "C" {
    fn ext_082afdf8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pick_table_slot__082b5b2c(value_byte: u32, ctx: u32, _unused2: u32, _unused3: u32) -> u32 {
    const BASE: u32 = 0x14242404;
    // Fixed-table reads: the unsafe boundary (volatile, as
    // in the C).
    let flag_a = unsafe { core::ptr::read_volatile((BASE + 1048) as *const u8) } as u32;
    let (slot, tag) = if flag_a & 1 == 0 {
        (BASE + 0x418, 0)
    } else {
        let flag_b = unsafe { core::ptr::read_volatile((BASE + 1168) as *const u8) } as u32;
        if flag_b & 1 != 0 {
            return 0;
        }
        (BASE + 0x490, 1)
    };
    // Slot stores and the FFI call: the unsafe boundary
    // (volatile, as in the C). The slot pointer is returned.
    unsafe {
        let flags = core::ptr::read_volatile(slot as *const u8) as u32;
        core::ptr::write_volatile(slot.wrapping_add(1) as *mut u8, value_byte as u8);
        let flags_set = flags | 1;
        core::ptr::write_volatile(slot as *mut u8, flags_set as u8);
        core::ptr::write_volatile(slot.wrapping_add(2) as *mut u8, tag as u8);
        let result = ext_082afdf8(value_byte, ctx, flags_set, tag);
        core::ptr::write_volatile(slot.wrapping_add(3) as *mut u8, result as u8);
    }
    slot
}
