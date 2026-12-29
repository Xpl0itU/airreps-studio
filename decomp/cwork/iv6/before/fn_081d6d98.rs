//! S865 stock function at 0x081d6d98 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d6d98.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).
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

#[no_mangle]
pub extern "C" fn fn_081d6d98(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses to the frame and the config structs: the unsafe boundary
    // (fixed addresses; the frame is the chain's frame
    // model). Only the first 1024 bytes are zeroed, as
    // in the C. Slot writes land at frame + 976..1012.
    unsafe {
        let mut frame = core::mem::MaybeUninit::<[u32; 512]>::uninit();
        let bp = frame.as_mut_ptr() as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let b = CFG as *const u8;
        let slot = |off: usize| bp.add(off) as *mut u32;
        let ub = |p: *const u8, off: usize| core::ptr::read_volatile(p.add(off)) as u32;
        let sb = |p: *const u8, off: usize| (core::ptr::read_volatile(p.add(off)) as i8) as i32 as u32;
        let hw = |p: *const u8, off: usize| {
            core::ptr::read_volatile(p.add(off) as *const u16) as u32
        };
        let wd = |p: *const u8, off: usize| core::ptr::read_volatile(p.add(off) as *const u32);
        let p1 = wd(b, 4) as *const u8;
        let p2 = wd(b, 8) as *const u8;
        core::ptr::write_volatile(slot(1012), ub(b, 12));
        core::ptr::write_volatile(slot(1008), ub(p1, 2));
        core::ptr::write_volatile(slot(1004), ub(p1, 1));
        core::ptr::write_volatile(slot(1000), ub(p1, 0));
        core::ptr::write_volatile(slot(996), hw(p2, 12));
        core::ptr::write_volatile(slot(992), hw(p2, 10));
        core::ptr::write_volatile(slot(988), hw(p2, 8));
        core::ptr::write_volatile(slot(984), hw(p2, 6));
        core::ptr::write_volatile(slot(980), hw(p2, 4));
        core::ptr::write_volatile(slot(976), hw(p2, 2));
        ext_0830a300(0x08339318, 0x06009BB6, 0x0B, hw(p2, 0));
        core::ptr::write_volatile(slot(1004), sb(b, 29));
        core::ptr::write_volatile(slot(1000), sb(b, 28));
        core::ptr::write_volatile(slot(996), sb(b, 27));
        core::ptr::write_volatile(slot(992), ub(b, 26));
        core::ptr::write_volatile(slot(988), ub(b, 24));
        core::ptr::write_volatile(slot(984), ub(b, 25));
        let p3 = wd(b, 16) as *const u8;
        core::ptr::write_volatile(slot(980), wd(p3, 8));
        core::ptr::write_volatile(slot(976), wd(p3, 4));
        let v = ext_08309260(0x08339318, 0x06009C16, 9, wd(p3, 0));
        if ub(b, 36) != 7 {
            return v;
        }
        core::ptr::write_volatile(slot(1004), sb(b, 44));
        core::ptr::write_volatile(slot(1000), sb(b, 43));
        core::ptr::write_volatile(slot(996), sb(b, 42));
        core::ptr::write_volatile(slot(992), sb(b, 41));
        core::ptr::write_volatile(slot(988), sb(b, 40));
        core::ptr::write_volatile(slot(984), sb(b, 39));
        core::ptr::write_volatile(slot(980), sb(b, 38));
        core::ptr::write_volatile(slot(976), ub(b, 37));
        ext_08309260(0x08339318, 0x06009C71, 9, wd(p3, 0))
    }
}
