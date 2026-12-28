//! S865 stock function at 0x081f7560 — Rust port (Task IR3),
//! refactored under Task IV to the human-written bar.
//! Original: the Task IJ3 readability rewrite in
//! `src/app/081f/app_fn_081f7560.c`.
//!
//! What it does (traced from the body): packs a record into
//! the top of the chain's 2048-byte frame model: five fields
//! are gathered from the stack-passed argument area at
//! frame + 1024 and above (reads transcribed verbatim, as
//! in the C) into frame words +988..+1008, the constant 2
//! goes to +1000, and `stored_word` to +984; then the
//! submit helper is called with the first three arguments
//! forwarded and a literal 1 in the fourth slot.

#![no_std]

extern "C" {
    fn ext_081f7474(_: u32, _: u32, _: u32, _: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn pack_frame_record__081f7560(
    fwd0: u32,
    fwd1: u32,
    fwd2: u32,
    stored_word: u32,
) -> u32 {
    // The C's 2048-byte frame, 4-aligned here by
    // construction ([u32; 512]).
    let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
    let bp = frame.as_mut_ptr() as *mut u8;
    // Frame accesses and the FFI call: the unsafe boundary
    // (the chain's frame model; volatile, as in the C).
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let field_1008 = core::ptr::read_volatile(bp.add(1040) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(1008) as *mut u32, field_1008);
        let field_1004 = core::ptr::read_volatile(bp.add(1036) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u32, field_1004);
        core::ptr::write_volatile(bp.add(1000) as *mut u32, 2);
        let field_996 = core::ptr::read_volatile(bp.add(1032) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, field_996);
        let field_992 = core::ptr::read_volatile(bp.add(1028) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, field_992);
        core::ptr::write_volatile(bp.add(984) as *mut u32, stored_word);
        let field_988 = core::ptr::read_volatile(bp.add(1024) as *const u8) as u32;
        core::ptr::write_volatile(bp.add(988) as *mut u32, field_988);
        ext_081f7474(fwd0, fwd1, fwd2, 1)
    }
}
