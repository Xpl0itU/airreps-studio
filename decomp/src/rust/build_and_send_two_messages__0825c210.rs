//! S865 stock function at 0x0825c210 — Rust port (Task IR),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825c210.c`.
//!
//! What it does (traced from the body): opens a session
//! through the first helper (a zero result goes to the
//! trace helper, whose result is returned), then builds
//! and sends two messages from length fields derived from
//! a halfword read out of a 16-byte local slot: each
//! message buffer is allocated, cleared, seeded from the
//! slot, stamped with header bytes 0x1D/0/2 and a type
//! byte (8 for the first, 4 for the second), an unaligned
//! length halfword at +7, and submitted through the same
//! three helpers. Returns the final helper's result.

#![no_std]

extern "C" {
    fn ext_081e6474(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08259ef4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825bdb8(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0825c01c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082665c0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309090(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_083096b0(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309de0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn build_and_send_two_messages__0825c210(handle: u32, ctx1: u32, ctx2: u32, ctx3: u32) -> u32 {
    // FFI call: the unsafe boundary.
    let session = unsafe { ext_0825bdb8(handle, ctx1, ctx2, ctx3) };
    if session == 0 {
        // FFI call: the unsafe boundary.
        return unsafe { ext_08309260(0x08339008, 0x060B7F7A, session, ctx3) };
    }
    let mut slot = core::mem::MaybeUninit::<[u32; 4]>::uninit();
    let bp = slot.as_mut_ptr() as *mut u8;
    // FFI calls and buffer accesses: the unsafe boundary.
    // Accesses mirror the C's volatile/plain mix; the
    // halfword stores at msg+7 are unaligned in the
    // original and use write_unaligned here.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let slot_addr = bp as u32;
        core::ptr::write(bp as *mut u32, 0x00040004);
        core::ptr::write(bp.add(4) as *mut u32, 0);
        ext_081e6474(0xF203, slot_addr.wrapping_add(4), session, 0x00040004);
        let base_half = core::ptr::read(bp.add(4) as *const u16) as u32;
        let len_tail = (base_half.wrapping_add(0xDE)) & 0xFFFF;
        let len_main = (base_half.wrapping_add(0xF0)) & 0xFFFF;
        let mut msg = ext_083096b0(len_main, slot_addr.wrapping_add(4), session,
                                  base_half.wrapping_add(0xF0));
        let len_mid = (base_half.wrapping_add(0xE5)) & 0xFFFF;
        if msg == 0 {
            return msg;
        }
        ext_082665c0(msg, 0, len_main, base_half.wrapping_add(0xF0));
        ext_08309de0(msg, slot_addr, 4, base_half.wrapping_add(0xF0));
        core::ptr::write_unaligned((msg + 7) as *mut u16,
                                   (base_half.wrapping_add(0xE7)) as u16);
        core::ptr::write_volatile((msg + 9) as *mut u8, 8);
        core::ptr::write_volatile((msg + 4) as *mut u8, 0x1D);
        core::ptr::write_volatile((msg + 5) as *mut u8, 0);
        core::ptr::write_volatile((msg + 6) as *mut u8, 2);
        core::ptr::write_volatile((msg + 10) as *mut u8, 0);
        ext_0825c01c(1, msg.wrapping_add(0xB), len_mid, base_half.wrapping_add(0xF0));
        let len_mid2 = (base_half.wrapping_add(0xE9)) & 0xFFFF;
        ext_08259ef4(handle, msg, len_main, base_half.wrapping_add(0xF0));
        ext_08309090(msg, msg, len_main, base_half.wrapping_add(0xF0));
        msg = ext_083096b0(len_mid2, msg, len_main, base_half.wrapping_add(0xF0));
        if msg == 0 {
            return msg;
        }
        ext_082665c0(msg, 0, len_mid2, base_half.wrapping_add(0xF0));
        ext_08309de0(msg, slot_addr, 4, base_half.wrapping_add(0xF0));
        let half_tail = base_half.wrapping_add(0xE0);
        core::ptr::write_volatile((msg + 9) as *mut u8, 4);
        core::ptr::write_volatile((msg + 4) as *mut u8, 0x1D);
        core::ptr::write_volatile((msg + 5) as *mut u8, 0);
        core::ptr::write_volatile((msg + 6) as *mut u8, 2);
        core::ptr::write_unaligned((msg + 7) as *mut u16, half_tail as u16);
        core::ptr::write_volatile((msg + 10) as *mut u8, 0);
        ext_0825c01c(0, msg.wrapping_add(0xB), len_tail, 4);
        ext_08259ef4(handle, msg, len_mid2, 4);
        ext_08309090(msg, msg, len_mid2, 4)
    }
}
