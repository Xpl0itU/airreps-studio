//! S865 stock function at 0x081d6d98 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d6d98.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV6 (scoped volatile
//! helpers, FFI calls in their own scoped blocks, control
//! flow in safe code).
//!
//! Understanding: partial — the mechanics are fully
//! traced (fields from the struct at 0x040243D4 and
//! from two structs it points to are marshalled into
//! the frame's slots at +976..+1012 around
//! three callee invocations, the last leg gated on the
//! struct's byte at +36 being 7), but what the
//! marshalling accomplishes is not established, so the
//! entry keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// The config struct whose fields are marshalled.
const CFG: u32 = 0x040243D4;
/// Config struct offsets (bytes): the two inner struct
/// pointers at +4/+8, the third at +16, the marshalled
/// bytes at +12 and +24..+29, the gate byte at +36 and
/// the second-leg bytes at +37..+44.
const CFG_OFF_PTR_4: u32 = 4;
const CFG_OFF_PTR_8: u32 = 8;
const CFG_OFF_BYTE_12: u32 = 12;
const CFG_OFF_PTR_16: u32 = 16;
const CFG_OFF_BYTE_24: u32 = 24;
const CFG_OFF_BYTE_25: u32 = 25;
const CFG_OFF_BYTE_26: u32 = 26;
const CFG_OFF_BYTE_27: u32 = 27;
const CFG_OFF_BYTE_28: u32 = 28;
const CFG_OFF_BYTE_29: u32 = 29;
const CFG_OFF_GATE_36: u32 = 36;
const CFG_OFF_BYTE_37: u32 = 37;
const CFG_OFF_BYTE_38: u32 = 38;
const CFG_OFF_BYTE_39: u32 = 39;
const CFG_OFF_BYTE_40: u32 = 40;
const CFG_OFF_BYTE_41: u32 = 41;
const CFG_OFF_BYTE_42: u32 = 42;
const CFG_OFF_BYTE_43: u32 = 43;
const CFG_OFF_BYTE_44: u32 = 44;
/// Frame slot offsets (bytes), filled in descending
/// order +1012 down to +976.
const SLOT_OFF_1012: u32 = 1012;
const SLOT_OFF_1008: u32 = 1008;
const SLOT_OFF_1004: u32 = 1004;
const SLOT_OFF_1000: u32 = 1000;
const SLOT_OFF_996: u32 = 996;
const SLOT_OFF_992: u32 = 992;
const SLOT_OFF_988: u32 = 988;
const SLOT_OFF_984: u32 = 984;
const SLOT_OFF_980: u32 = 980;
const SLOT_OFF_976: u32 = 976;

/// Volatile byte read at a raw address (the config
/// struct and the structs it points to are raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile signed byte read at a raw address,
/// sign-extended as the C's sb loads are.
#[inline(always)]
fn read_i8(addr: u32) -> u32 {
    unsafe { (core::ptr::read_volatile(addr as *const i8) as i32) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word read at a raw address.
#[inline(always)]
fn read_u32(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u32) }
}

/// Zero the frame's first 1024 bytes, as in the C (the
/// frame is the chain's frame model; one scoped block).
/// Only the first 1024 bytes are zeroed, as in the C;
/// slot writes land at frame + 976..1012.
#[inline(always)]
fn zero_frame(bp: *mut u8) {
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
}

/// Volatile word write into a frame slot at a byte
/// offset.
#[inline(always)]
fn slot_write(bp: *mut u8, off: u32, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off as usize) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_081d6d98(_unused0: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    zero_frame(bp);
    let b = CFG;
    let p1 = read_u32(b.wrapping_add(CFG_OFF_PTR_4));
    let p2 = read_u32(b.wrapping_add(CFG_OFF_PTR_8));
    slot_write(bp, SLOT_OFF_1012, read_u8(b.wrapping_add(CFG_OFF_BYTE_12)));
    slot_write(bp, SLOT_OFF_1008, read_u8(p1.wrapping_add(2)));
    slot_write(bp, SLOT_OFF_1004, read_u8(p1.wrapping_add(1)));
    slot_write(bp, SLOT_OFF_1000, read_u8(p1.wrapping_add(0)));
    slot_write(bp, SLOT_OFF_996, read_u16(p2.wrapping_add(12)));
    slot_write(bp, SLOT_OFF_992, read_u16(p2.wrapping_add(10)));
    slot_write(bp, SLOT_OFF_988, read_u16(p2.wrapping_add(8)));
    slot_write(bp, SLOT_OFF_984, read_u16(p2.wrapping_add(6)));
    slot_write(bp, SLOT_OFF_980, read_u16(p2.wrapping_add(4)));
    slot_write(bp, SLOT_OFF_976, read_u16(p2.wrapping_add(2)));
    // FFI call in its own scoped block.
    unsafe { ext_0830a300(0x08339318, 0x06009BB6, 0x0B, read_u16(p2.wrapping_add(0))) };
    slot_write(bp, SLOT_OFF_1004, read_i8(b.wrapping_add(CFG_OFF_BYTE_29)));
    slot_write(bp, SLOT_OFF_1000, read_i8(b.wrapping_add(CFG_OFF_BYTE_28)));
    slot_write(bp, SLOT_OFF_996, read_i8(b.wrapping_add(CFG_OFF_BYTE_27)));
    slot_write(bp, SLOT_OFF_992, read_u8(b.wrapping_add(CFG_OFF_BYTE_26)));
    slot_write(bp, SLOT_OFF_988, read_u8(b.wrapping_add(CFG_OFF_BYTE_24)));
    slot_write(bp, SLOT_OFF_984, read_u8(b.wrapping_add(CFG_OFF_BYTE_25)));
    let p3 = read_u32(b.wrapping_add(CFG_OFF_PTR_16));
    slot_write(bp, SLOT_OFF_980, read_u32(p3.wrapping_add(8)));
    slot_write(bp, SLOT_OFF_976, read_u32(p3.wrapping_add(4)));
    // FFI call in its own scoped block.
    let v = unsafe { ext_08309260(0x08339318, 0x06009C16, 9, read_u32(p3.wrapping_add(0))) };
    if read_u8(b.wrapping_add(CFG_OFF_GATE_36)) != 7 {
        return v;
    }
    slot_write(bp, SLOT_OFF_1004, read_i8(b.wrapping_add(CFG_OFF_BYTE_44)));
    slot_write(bp, SLOT_OFF_1000, read_i8(b.wrapping_add(CFG_OFF_BYTE_43)));
    slot_write(bp, SLOT_OFF_996, read_i8(b.wrapping_add(CFG_OFF_BYTE_42)));
    slot_write(bp, SLOT_OFF_992, read_i8(b.wrapping_add(CFG_OFF_BYTE_41)));
    slot_write(bp, SLOT_OFF_988, read_i8(b.wrapping_add(CFG_OFF_BYTE_40)));
    slot_write(bp, SLOT_OFF_984, read_i8(b.wrapping_add(CFG_OFF_BYTE_39)));
    slot_write(bp, SLOT_OFF_980, read_i8(b.wrapping_add(CFG_OFF_BYTE_38)));
    slot_write(bp, SLOT_OFF_976, read_u8(b.wrapping_add(CFG_OFF_BYTE_37)));
    // FFI call in its own scoped block.
    unsafe { ext_08309260(0x08339318, 0x06009C71, 9, read_u32(p3.wrapping_add(0))) }
}
