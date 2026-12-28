//! S865 stock function at 0x0835e978 — Rust port (Task IR4
//! batch 1), refactored and renamed under Task IV (name:
//! Task IS2 decision for this record). Original: the Task
//! IJ3 readability rewrite in
//! `src/app/0835/app_fn_0835e978.c`.
//!
//! What it does (traced from the body): polls the counter
//! word at the fixed block 0xB0010000 + 268 until two
//! consecutive reads agree, sampling the halfword at +272
//! alongside; adds `addend` to the sampled halfword under
//! the 0x9C4 wrap (on wrap the base word advances by 4);
//! writes the base and the wrapped value to the out record
//! when non-null, and back to the block at +804/+808.
//! Returns the wrapped value.

#![no_std]

#[no_mangle]
pub extern "C" fn hw_timestamp_read_add__0835e978(addend: u32, out: u32, _unused2: u32, _unused3: u32) -> u32 {
    // Volatile accesses over the fixed register block and
    // the caller-supplied out record: the unsafe boundary.
    unsafe {
        let block = 0xB0010000u32 as *mut u8;
        let counter_word;
        let counter_half;
        loop {
            let first = core::ptr::read_volatile(block.add(268) as *const u32);
            let half = core::ptr::read_volatile(block.add(272) as *const u16) as u32;
            if core::ptr::read_volatile(block.add(268) as *const u32) == first {
                counter_word = first;
                counter_half = half;
                break;
            }
        }
        let mut base = counter_word;
        let mut value = addend.wrapping_add(counter_half & 0xFFFF) & 0xFFFF;
        if value > 0x9C3 {
            value = value.wrapping_sub(0x9C4) & 0xFFFF;
            base = base.wrapping_add(4);
        }
        if out != 0 {
            core::ptr::write_volatile(out as *mut u32, base);
            core::ptr::write_volatile((out as *mut u8).add(4) as *mut u16, value as u16);
        }
        core::ptr::write_volatile(block.add(804) as *mut u32, base);
        core::ptr::write_volatile(block.add(808) as *mut u32, value);
        value
    }
}
