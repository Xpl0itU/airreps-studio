//! S865 stock function at 0x081f2210 — Rust port (Task IR3),
//! refactored under Task IV batch 2. Original: the Task IJ2
//! readability rewrite in `src/app/081f/app_fn_081f2210.c`.
//!
//! What it does (traced from the body): looks up an entry
//! with a first callee (tag pair 0x5B / 0x0E12, the second
//! argument as key) and returns the null result unchanged
//! if the lookup fails. With a non-null first argument
//! whose byte at +6 equals 1, it runs a probe callee and,
//! on a nonzero probe result, a reporting callee. It then
//! clears the byte at the entry and returns the entry.
//! Arguments 2 and 3 are unused.

#![no_std]

extern "C" {
    fn ext_081f4214(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0822600c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081f2210(record: u32, key: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI lookup call: the unsafe boundary, as in the C.
    // The chain binds each ext_ name to the stock callee.
    let entry = unsafe { ext_081f4214(0x5B, 0x0E12, 1, key) };
    if entry == 0 {
        return entry;
    }
    if record != 0 {
        // Volatile read of the record's flag byte: the
        // unsafe boundary.
        let flag = unsafe { core::ptr::read_volatile(record.wrapping_add(6) as *const u8) } as u32;
        if flag == 1 {
            // FFI probe and reporting calls: the unsafe
            // boundary.
            unsafe {
                let probe = ext_0822600c(flag, flag, 3, flag);
                if probe != 0 {
                    ext_08309e10(0x083393DC, 0x06023723, 0, flag);
                }
            }
        }
    }
    // Volatile clear of the entry's first byte: the unsafe
    // boundary.
    unsafe {
        core::ptr::write_volatile(entry as *mut u8, 0u8);
    }
    entry
}
