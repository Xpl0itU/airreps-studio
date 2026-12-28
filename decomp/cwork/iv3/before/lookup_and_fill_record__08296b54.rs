//! S865 stock function at 0x08296b54 — Rust port (Task IR2),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/0829/app_fn_08296b54.c`.
//!
//! What it does (traced from the body; the port's original
//! name evidence): looks a record up through the lookup
//! helper keyed on (mode, value + 0x13); a mode above 1
//! first triggers a diagnostic report, and a failed lookup
//! reports and returns 0. When mode is 1, fills fields of
//! the found record: the key halfword at +4, the mode byte
//! at +16 and +17, zero bytes at +6 and +7. Returns the
//! record pointer.

#![no_std]

extern "C" {
    fn ext_081fc33c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081fc7fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082822e4(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn lookup_and_fill_record__08296b54(mode: u32, value: u32, _unused2: u32, _unused3: u32) -> u32 {
    // FFI calls and volatile stores into the found record:
    // the unsafe boundary, mirroring the C's access mix.
    unsafe {
        if mode > 1 {
            ext_081fc7fc(0, 0x060E343A + 0x56, 0x060E343A, 0x33);
        }
        let key = value.wrapping_add(0x13);
        let record = ext_082822e4(mode, key, 0x0832E66E, 0x36);
        if record == 0 {
            ext_081fc33c(0x0830F84D, 0x06050B7B, 0, 0x36);
            return 0;
        }
        if mode == 1 {
            core::ptr::write_volatile(record.wrapping_add(4) as *mut u16, key as u16);
            core::ptr::write_volatile(record.wrapping_add(16) as *mut u8, mode as u8);
            core::ptr::write_volatile(record.wrapping_add(6) as *mut u8, 0);
            core::ptr::write_volatile(record.wrapping_add(7) as *mut u8, 0);
            core::ptr::write_volatile(record.wrapping_add(17) as *mut u8, mode as u8);
        }
        record
    }
}
