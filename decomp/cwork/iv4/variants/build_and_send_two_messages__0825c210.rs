//! S865 stock function at 0x0825c210 — Rust port (Task IR),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ readability rewrite in
//! `src/app/0825/app_fn_0825c210.c`. Rewritten to idiom
//! standard v2 under Task IV4 (scoped volatile helpers,
//! the slot zeroing as one scoped block, the slot's
//! plain word stores through the initialised reference,
//! FFI calls in their own scoped blocks).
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

/// Volatile byte store at a raw address (the allocated
/// message buffers' header bytes).
#[inline(always)]
fn write_u8(addr: u32, value: u8) {
    unsafe { core::ptr::write_volatile(addr as *mut u8, value) }
}

/// Unaligned halfword store at a raw address (the
/// length halfword at message + 7 is unaligned in the
/// original).
#[inline(always)]
fn write_u16_unaligned(addr: u32, value: u16) {
    unsafe { core::ptr::write_unaligned(addr as *mut u16, value) }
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
    // Slot zeroing: one scoped block for the compound
    // raw operation.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(16) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    // The slot is initialised past this point; its plain
    // stores and reads go through the reference.
    let slot_ref = unsafe { slot.assume_init_mut() };
    let slot_addr = bp as u32;
    slot_ref[0] = 0x00040004;
    slot_ref[1] = 0;
    // FFI calls: each is its own scoped block.
    unsafe { ext_081e6474(0xF203, slot_addr.wrapping_add(4), session, 0x00040004) };
    let base_half = slot_ref[1] & 0xFFFF;
    let len_tail = base_half.wrapping_add(0xDE) & 0xFFFF;
    let len_main = base_half.wrapping_add(0xF0) & 0xFFFF;
    let mut msg = unsafe { ext_083096b0(len_main, slot_addr.wrapping_add(4), session, base_half.wrapping_add(0xF0)) };
    let len_mid = base_half.wrapping_add(0xE5) & 0xFFFF;
    if msg == 0 {
        return msg;
    }
    unsafe { ext_082665c0(msg, 0, len_main, base_half.wrapping_add(0xF0)) };
    unsafe { ext_08309de0(msg, slot_addr, 4, base_half.wrapping_add(0xF0)) };
    write_u16_unaligned(msg.wrapping_add(7), base_half.wrapping_add(0xE7) as u16);
    write_u8(msg.wrapping_add(9), 8);
    write_u8(msg.wrapping_add(4), 0x1D);
    write_u8(msg.wrapping_add(5), 0);
    write_u8(msg.wrapping_add(6), 2);
    write_u8(msg.wrapping_add(10), 0);
    unsafe { ext_0825c01c(1, msg.wrapping_add(0xB), len_mid, base_half.wrapping_add(0xF0)) };
    let len_mid2 = base_half.wrapping_add(0xE9) & 0xFFFF;
    unsafe { ext_08259ef4(handle, msg, len_main, base_half.wrapping_add(0xF0)) };
    unsafe { ext_08309090(msg, msg, len_main, base_half.wrapping_add(0xF0)) };
    msg = unsafe { ext_083096b0(len_mid2, msg, len_main, base_half.wrapping_add(0xF0)) };
    if msg == 0 {
        return msg;
    }
    unsafe { ext_082665c0(msg, 0, len_mid2, base_half.wrapping_add(0xF0)) };
    unsafe { ext_08309de0(msg, slot_addr, 4, base_half.wrapping_add(0xF0)) };
    let half_tail = base_half.wrapping_add(0xE0);
    write_u8(msg.wrapping_add(9), 4);
    write_u8(msg.wrapping_add(4), 0x1D);
    write_u8(msg.wrapping_add(5), 0);
    write_u8(msg.wrapping_add(6), 2);
    write_u16_unaligned(msg.wrapping_add(7), half_tail as u16);
    write_u8(msg.wrapping_add(10), 0);
    unsafe { ext_0825c01c(0, msg.wrapping_add(0xB), len_tail, 4) };
    unsafe { ext_08259ef4(handle, msg, len_mid2, 4) };
    unsafe { ext_08309090(msg, msg, len_mid2, 4) }
}
