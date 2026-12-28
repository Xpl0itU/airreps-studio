//! S865 stock function at 0x0834615c — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/0834/app_fn_0834615c.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json). Rewritten to
//! idiom standard v2 under Task IV3 (scoped frame helpers
//! with named offsets, the frame zeroing as one scoped
//! block).
//!
//! Understanding: full (mechanics) — stages a copy in
//! the frame: when the count argument exceeds 0x14 the
//! entry value is returned untouched. Otherwise that
//! many words are copied from the pointer held in the
//! frame's stack-argument slot (+1024) into the frame
//! at +920, a descriptor is built at frame + 880 (self
//! + 8, the data pointer at +904, the byte count at
//! +908, zero at +912), and the consumer callee runs
//! with operation 0x11.

#![no_std]

extern "C" {
    fn ext_083460a8(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// Frame offsets: the descriptor at +880, the staged
// copy at +920, the source pointer in the
// stack-argument slot at +1024 (the chain's frame
// model, so the names stay mechanical).
const DESC_OFF_880: usize = 880;
const DESC_SELF_OFF_888: u32 = 888;
const DESC_DATA_OFF_904: usize = 904;
const DESC_COUNT_OFF_908: usize = 908;
const DESC_ZERO_OFF_912: usize = 912;
const COPY_OFF_920: usize = 920;
const SRC_SLOT_OFF_1024: usize = 1024;
/// Counts above this are returned untouched.
const MAX_COUNT: u32 = 0x14;

/// Volatile word read at a raw address (the frame or
/// the caller-supplied source, both raw).
#[inline(always)]
fn read_u32(addr: *const u32) -> u32 {
    unsafe { core::ptr::read_volatile(addr) }
}

/// Volatile word store at a raw address.
#[inline(always)]
fn write_u32(addr: *mut u32, value: u32) {
    unsafe { core::ptr::write_volatile(addr, value) }
}

#[no_mangle]
pub extern "C" fn stage_frame_copy__0834615c(entry_value: u32, fwd1: u32, fwd2: u32, count: u32) -> u32 {
    // The C's 2048-byte frame: descriptor at +880,
    // staged copy at +920, source pointer in the
    // stack-argument slot at +1024. The frame is part
    // of the chain's frame model, so it stays a raw
    // buffer; only the first 1024 bytes are zeroed,
    // as in the C.
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame zeroing: one scoped block for the compound
    // raw operation (the volatile loop is the chain-
    // honest initialisation; see the v2 standard §2).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
    }
    let frame_addr = bp as u32;
    if count > MAX_COUNT {
        return entry_value;
    }
    // The copy extent is the caller's count (an
    // unprovable extent), so the copy walks raw
    // pointers through the scoped helpers, as in the C.
    let src = read_u32(unsafe { bp.add(SRC_SLOT_OFF_1024) } as *const u32);
    let sp = src as *const u32;
    let dst = unsafe { bp.add(COPY_OFF_920) } as *mut u32;
    for i in 0..count as usize {
        let v = read_u32(unsafe { sp.add(i) });
        write_u32(unsafe { dst.add(i) }, v);
    }
    write_u32(unsafe { bp.add(DESC_ZERO_OFF_912) } as *mut u32, 0);
    write_u32(
        unsafe { bp.add(DESC_OFF_880) } as *mut u32,
        frame_addr.wrapping_add(DESC_SELF_OFF_888),
    );
    write_u32(
        unsafe { bp.add(DESC_DATA_OFF_904) } as *mut u32,
        frame_addr.wrapping_add(COPY_OFF_920 as u32),
    );
    write_u32(unsafe { bp.add(DESC_COUNT_OFF_908) } as *mut u32, count << 2);
    unsafe { ext_083460a8(entry_value, fwd1, 0x11, fwd2) }
}
