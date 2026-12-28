//! S865 stock function at 0x082c7ce8 — Rust port (Task IR6)
//! of the Task IJ readability rewrite in
//! `src/app/082c/app_fn_082c7ce8.c`. Written to the Task
//! IX idiom standard v2: scoped volatile helpers, the
//! 8-byte outgoing record built in safe code after its
//! explicit volatile zeroing (a zeroed array literal is
//! chain-refused), each FFI call in its own unsafe
//! block. Proof is the fw-opt adjudication of this
//! source through fw_opt_driver_rs.py (see RESULTS-IR6 /
//! adjudication-ir6.json).
//!
//! Understanding: partial — the mechanics are traced
//! (a state byte at the head of the object dispatches:
//! a callee first validates against the global record;
//! state 0 runs a callee, stores its result as a
//! halfword and flips the state to 1; state 1 resolves
//! a table entry through the global, copies a byte into
//! the global record, and sends an assembled 8-byte
//! record onward; any other state is logged and
//! rejected), but the state machine's meaning is not
//! established, so the entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_081fd344(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08267dd4(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082bb5fc(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf614(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082cf654(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d287c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2d38(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_082d2e18(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309150(_: u32, _: u32, _: u32, _: u32) -> u32;
}

/// Fixed slot holding the global record pointer.
const GLOBAL_SLOT: u32 = 0x14242DCC;

/// One volatile word read.
#[inline(always)]
unsafe fn read_word(addr: u32) -> u32 {
    core::ptr::read_volatile(addr as *const u32)
}

/// One volatile halfword read.
#[inline(always)]
unsafe fn read_half(addr: u32) -> u16 {
    core::ptr::read_volatile(addr as *const u16)
}

/// One volatile halfword write.
#[inline(always)]
unsafe fn write_half(addr: u32, value: u16) {
    core::ptr::write_volatile(addr as *mut u16, value)
}

/// One volatile byte read.
#[inline(always)]
unsafe fn read_byte(addr: u32) -> u8 {
    core::ptr::read_volatile(addr as *const u8)
}

/// One volatile byte write.
#[inline(always)]
unsafe fn write_byte(addr: u32, value: u8) {
    core::ptr::write_volatile(addr as *mut u8, value)
}

#[no_mangle]
pub extern "C" fn fn_082c7ce8(obj: u32, a1: u32, a2: u32, _a3: u32) -> u32 {
    let g = unsafe { read_word(GLOBAL_SLOT) };
    let b4 = unsafe { read_byte(g.wrapping_add(4)) } as u32;
    let v = unsafe { ext_082d2d38(b4, obj, a2, g) };
    if v == 0 {
        return 1;
    }
    let mut b0 = unsafe { read_byte(obj) } as u32;
    unsafe { ext_081fd344(0, 0x060C8B28, 1, b0) };
    b0 = unsafe { read_byte(obj) } as u32;
    if b0 == 0 {
        let v2 = unsafe { ext_082cf654(2, 0x060C8B28, 1, b0) };
        unsafe { write_half(obj.wrapping_add(8), v2 as u16) };
        unsafe { write_byte(obj, 1) };
        return 1;
    }
    if b0 != 1 {
        unsafe { ext_08267dd4(0x0832E881, 0x0832FF87, 0x217D, b0) };
        return 0;
    }
    let b1 = unsafe { read_byte(obj.wrapping_add(1)) } as u32;
    let gg = unsafe { read_word(GLOBAL_SLOT) };
    let s4 = unsafe { ext_082d287c(gg.wrapping_add(0x334), b1 | 0x1E, 1, b0) };
    if s4 == 0 {
        return 0;
    }
    let h = unsafe { read_half(s4) } as u32;
    let gg2 = unsafe { read_word(GLOBAL_SLOT) };
    let bb = unsafe { read_byte(h.wrapping_add(s4).wrapping_add(1)) };
    unsafe { write_byte(gg2.wrapping_add(471), bb) };
    let field4 = unsafe { read_byte(gg2.wrapping_add(4)) } as u32;
    let word12 = unsafe { read_word(obj.wrapping_add(12)) };
    unsafe { ext_082cf614(field4, 0, 2, word12) };

    // The C's 8-byte outgoing record: zeroed by a
    // volatile loop, then the two words and the two
    // overwritten bytes are stored (plain stores in the
    // C). Every byte is written before the address
    // escapes to the callees.
    let mut storage = core::mem::MaybeUninit::<[u8; 8]>::uninit();
    let bp = storage.as_mut_ptr() as *mut u8;
    unsafe {
        for off in 0..8usize {
            core::ptr::write_volatile(bp.add(off), 0);
        }
    }
    let abuf: &mut [u8; 8] = unsafe { &mut *(bp as *mut [u8; 8]) };
    for (i, byte) in obj.to_le_bytes().iter().enumerate() {
        abuf[i] = *byte;
    }
    for (i, byte) in a1.to_le_bytes().iter().enumerate() {
        abuf[4 + i] = *byte;
    }
    abuf[4] = b1 as u8;
    abuf[5] = 0xF;
    let abufaddr = abuf.as_ptr() as u32;
    let v5 = unsafe { ext_082d2e18(obj, 0, 2, 0xF) };
    unsafe { ext_082bb5fc(abufaddr.wrapping_add(4), v5, 2, 0xF) };
    unsafe { ext_08309150(s4, v5, 2, 0xF) };
    2
}
