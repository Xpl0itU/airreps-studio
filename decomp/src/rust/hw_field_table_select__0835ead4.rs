//! S865 stock function at 0x0835ead4 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the readability
//! rewrite in `src/app/0835/app_fn_0835ead4.c`.
//!
//! What it does (traced from the body): reads a hardware
//! field byte at 0xB0010000 + 468, masks it to 3 bits, and
//! returns the table word at 0x14245FFC indexed by the
//! selector (1 -> word 0, 2 -> word 1, 4 -> word 2). Any
//! other selector reports through the diagnostic helper
//! and returns 0. All four arguments are unused.

#![no_std]

extern "C" {
    fn ext_08366848(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn hw_field_table_select__0835ead4(
    _unused0: u32,
    _unused1: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    const TABLE: u32 = 0x14245FFC;
    // MMIO read: the unsafe boundary (volatile, as in the C).
    let selector = unsafe { core::ptr::read_volatile((0xB0010000u32 + 468) as *const u8) } as u32 & 7;
    let word_index = match selector {
        1 => 0,
        2 => 1,
        4 => 2,
        _ => {
            // FFI report call: the unsafe boundary.
            unsafe { ext_08366848(0x0832E881, 0x08331212, 0x8E, selector) };
            return 0;
        }
    };
    // Table read through the fixed address: the unsafe
    // boundary (volatile, as in the C).
    unsafe { core::ptr::read_volatile((TABLE + 4 * word_index) as *const u32) }
}
