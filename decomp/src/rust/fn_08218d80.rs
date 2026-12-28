//! S865 stock function at 0x08218d80 — Rust port (Task IR5)
//! of the Task IJ2 readability rewrite in
//! `src/app/0821/app_fn_08218d80.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR5 / adjudication-ir5.json). Rewritten to
//! idiom standard v2 under Task IV5 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block, the FFI call in its own scoped block).
//!
//! Understanding: partial — the mechanics are fully traced
//! (a decision tree over the bytes at the first argument
//! plus 127/+124/+125 and the halfword at +124 picks a
//! code — 0x46, 0x44 or 0 — the three bytes are staged
//! into the frame at +1000/+1004/+1008 as the log call's
//! payload, and the code is both logged and returned), but
//! what the bytes classify is not established, so the entry
//! keeps its fn_ name.

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Task JU frame-model fix: the frame is a stack
// local (MaybeUninit, initialised by the entry's
// volatile zeroing) rather than a static, so this
// object carries no .bss section.

/// Record offsets of the classified bytes (mechanical).
const BYTE_OFF_124: u32 = 124;
const BYTE_OFF_125: u32 = 125;
const BYTE_OFF_127: u32 = 127;
/// Frame offsets of the staged payload words.
const STAGE_WORD_OFF_1000: usize = 1000;
const STAGE_WORD_OFF_1004: usize = 1004;
const STAGE_WORD_OFF_1008: usize = 1008;

/// Volatile byte read at a raw address (the caller
/// record is raw memory).
#[inline(always)]
fn read_u8(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u8) as u32 }
}

/// Volatile halfword read at a raw address.
#[inline(always)]
fn read_u16(addr: u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr as *const u16) as u32 }
}

/// Volatile word store into the frame at `off` (the
/// frame is the chain's raw model, never a reference).
#[inline(always)]
fn frame_write_u32(bp: *mut u8, off: usize, value: u32) {
    unsafe { core::ptr::write_volatile(bp.add(off) as *mut u32, value) }
}

#[no_mangle]
pub extern "C" fn fn_08218d80(record: u32, _unused1: u32, _unused2: u32, _unused3: u32) -> u32 {
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation. Only the first 1024 bytes of the
    // frame are zeroed, as in the C.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let byte_at_127 = read_u8(record.wrapping_add(BYTE_OFF_127));
    let byte_at_124 = read_u8(record.wrapping_add(BYTE_OFF_124));
    let byte_at_125 = read_u8(record.wrapping_add(BYTE_OFF_125));
    let code = if byte_at_127 == 0x44 {
        0x46
    } else if byte_at_127 == 0x46 {
        0x44
    } else if byte_at_124 == 1 {
        0x46
    } else if byte_at_124 & 0xFD == 0 {
        0x44
    } else {
        let half_at_124 = read_u16(record.wrapping_add(BYTE_OFF_124));
        if half_at_124 == 0x1FF {
            0x46
        } else if half_at_124 == 0xFF {
            0x44
        } else if byte_at_124 >= 5 {
            0
        } else if byte_at_125 == 1 {
            0x46
        } else if byte_at_125 == 0 {
            0x44
        } else {
            0
        }
    };
    frame_write_u32(bp, STAGE_WORD_OFF_1004, byte_at_124);
    frame_write_u32(bp, STAGE_WORD_OFF_1008, byte_at_125);
    frame_write_u32(bp, STAGE_WORD_OFF_1000, byte_at_127);
    unsafe { ext_08309260(0x08339484, 0x0607BFE2, 4, code) };
    code
}
