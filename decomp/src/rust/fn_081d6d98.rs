//! S865 stock function at 0x081d6d98 — Rust port (Task IR4)
//! of the Task IJ2 readability rewrite in
//! `src/app/081d/app_fn_081d6d98.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR4 / adjudication-ir4.json).

#![no_std]

extern "C" {
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a300(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static: the log
// calls' stack-passed payload area, rebuilt before each
// call. Mirrored as a static cell, per the IR2 pattern.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_081d6d98(_a0: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    // FFI calls and volatile accesses: the unsafe
    // boundary, in the C's exact order.
    unsafe {
        let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let b: u32 = 0x040243D4;
        let bb = b as *mut u8;
        let p1 = core::ptr::read_volatile(bb.add(4) as *const u32);
        let p2 = core::ptr::read_volatile(bb.add(8) as *const u32);
        let v = core::ptr::read_volatile(bb.add(12)) as u32;
        core::ptr::write_volatile(bp.add(1012) as *mut u32, v);
        let v = core::ptr::read_volatile((p1 as *mut u8).add(2)) as u32;
        core::ptr::write_volatile(bp.add(1008) as *mut u32, v);
        let v = core::ptr::read_volatile((p1 as *mut u8).add(1)) as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u32, v);
        let v = core::ptr::read_volatile(p1 as *const u8) as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(12) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(10) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(8) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(988) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(6) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(984) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(4) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(980) as *mut u32, v);
        let v = core::ptr::read_volatile((p2 as *mut u8).add(2) as *const u16) as u32;
        core::ptr::write_volatile(bp.add(976) as *mut u32, v);
        let h = core::ptr::read_volatile(p2 as *const u16) as u32;
        ext_0830a300(0x08339318, 0x06009BB6, 0x0B, h);
        let v = core::ptr::read_volatile(bb.add(29) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(28) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(27) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(26)) as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(24)) as u32;
        core::ptr::write_volatile(bp.add(988) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(25)) as u32;
        core::ptr::write_volatile(bp.add(984) as *mut u32, v);
        let p3 = core::ptr::read_volatile(bb.add(16) as *const u32);
        let v = core::ptr::read_volatile((p3 as *mut u8).add(8) as *const u32);
        core::ptr::write_volatile(bp.add(980) as *mut u32, v);
        let v = core::ptr::read_volatile((p3 as *mut u8).add(4) as *const u32);
        core::ptr::write_volatile(bp.add(976) as *mut u32, v);
        let arg = core::ptr::read_volatile(p3 as *const u32);
        let v = ext_08309260(0x08339318, 0x06009C16, 9, arg);
        if core::ptr::read_volatile(bb.add(36)) != 7 {
            return v;
        }
        let v = core::ptr::read_volatile(bb.add(44) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(1004) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(43) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(1000) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(42) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(996) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(41) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(992) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(40) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(988) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(39) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(984) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(38) as *const i8) as i32 as u32;
        core::ptr::write_volatile(bp.add(980) as *mut u32, v);
        let v = core::ptr::read_volatile(bb.add(37)) as u32;
        core::ptr::write_volatile(bp.add(976) as *mut u32, v);
        let arg = core::ptr::read_volatile(p3 as *const u32);
        ext_08309260(0x08339318, 0x06009C71, 9, arg)
    }
}
