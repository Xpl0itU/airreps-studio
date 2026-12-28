//! S865 stock function at 0x081d1138 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the readability
//! rewrite in `src/app/081d/app_fn_081d1138.c`.
//!
//! What it does (traced from the body): polls a status
//! helper (request 2, key 0x6B) through a local slot word
//! initialised to 0x01078000, up to 0x3D times, until the
//! returned status byte clears. On timeout it reports
//! through the two diagnostic helpers. Always returns 1.
//! All four arguments are unused.

#![no_std]

extern "C" {
    fn ext_081d0730(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_081d0f54(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309e10(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn poll_status_until_clear__081d1138(
    _unused0: u32,
    _unused1: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    let mut slot_buf = [0u32; 2];
    let slot_addr = slot_buf.as_mut_ptr() as u32 + 4;
    // Volatile zeroing, the plain slot-word store and the
    // FFI calls: the unsafe boundary, in the C's order.
    unsafe {
        let base = slot_buf.as_mut_ptr() as *mut u8;
        let mut zp = base;
        while zp < base.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        core::ptr::write(base.add(4) as *mut u32, 0x01078000);
        let mut retries: u32 = 0x3D;
        loop {
            let status = ext_081d0730(2, 0x6B, slot_addr, 4);
            if (status & 0xFF) == 0 {
                break;
            }
            retries = retries.wrapping_sub(1) & 0xFF;
            if retries == 0 {
                let token = ext_08309e10(0x08339318, 0x0600428D, 0, 4);
                ext_081d0f54(token, 0x0600428D, 0, 4);
                break;
            }
        }
    }
    1
}
