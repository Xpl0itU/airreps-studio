//! S865 stock function at 0x081d1138 — Rust port (Task IR3),
//! refactored and renamed under Task IV (name: Task IS2
//! decision for this record). Original: the readability
//! rewrite in `src/app/081d/app_fn_081d1138.c`. Rewritten
//! to idiom standard v2 under Task IV4 (the slot zeroing
//! as one scoped block, the plain slot-word store
//! through a scoped helper, FFI calls in their own
//! scoped blocks, the poll loop in safe code).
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

/// The slot word's initial value.
const SLOT_INIT: u32 = 0x01078000;
/// The poll's retry budget.
const RETRIES: u32 = 0x3D;

/// Plain word store at a raw address (the slot word's
/// initial store is a plain store in the C, not
/// volatile).
#[inline(always)]
fn write_plain_u32(addr: *mut u32, value: u32) {
    unsafe { core::ptr::write(addr, value) }
}

#[no_mangle]
pub extern "C" fn poll_status_until_clear__081d1138(
    _unused0: u32,
    _unused1: u32,
    _unused2: u32,
    _unused3: u32,
) -> u32 {
    // The C's 8-byte local slot; only its second word's
    // address escapes, to the status helper.
    let mut slot_buf = core::mem::MaybeUninit::<[u32; 2]>::uninit();
    let base = slot_buf.as_mut_ptr() as *mut u8;
    let slot_addr = base as u32 + 4;
    // Slot zeroing: one scoped block for the compound
    // raw operation (volatile byte by byte, as in the
    // C).
    unsafe {
        let mut zp = base;
        while zp < base.add(8) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    write_plain_u32(base.wrapping_add(4) as *mut u32, SLOT_INIT);
    let mut retries: u32 = RETRIES;
    loop {
        // FFI call: the unsafe boundary.
        let status = unsafe { ext_081d0730(2, 0x6B, slot_addr, 4) };
        if (status & 0xFF) == 0 {
            break;
        }
        retries = retries.wrapping_sub(1) & 0xFF;
        if retries == 0 {
            // FFI calls: each is its own scoped block.
            let token = unsafe { ext_08309e10(0x08339318, 0x0600428D, 0, 4) };
            unsafe { ext_081d0f54(token, 0x0600428D, 0, 4) };
            break;
        }
    }
    1
}
