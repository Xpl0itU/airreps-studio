//! S865 stock function at 0x08258c10 — Rust port (Task IR3)
//! of the Task IJ2 readability rewrite in
//! `src/app/0825/app_fn_08258c10.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR3 / adjudication-ir3.json).

#![no_std]

extern "C" {
    fn ext_081e640c(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_08309260(_: u32, _: u32, _: u32, _: u32) -> u32;
    fn ext_0830a0c0(_: u32, _: u32, _: u32, _: u32) -> u32;
}

// The C's frame is a function-local static working
// buffer: pointers into it are passed to both callees
// and its cells are reloaded afterwards, exactly as in
// the C.
static mut FRAME: [u32; 512] = [0; 512];

#[no_mangle]
pub extern "C" fn fn_08258c10(a0: u32, a1: u32, _a2: u32, a3: u32) -> u32 {
    let bp = core::ptr::addr_of_mut!(FRAME) as *mut u8;
    // FFI calls and volatile accesses: the unsafe boundary.
    unsafe {
        let mut zp = bp;
        while zp < bp.add(1024) {
            core::ptr::write_volatile(zp, 0);
            zp = zp.add(1);
        }
        let frame_addr = bp as u32;
        core::ptr::write_volatile(bp.add(1012) as *mut u32, 0);
        core::ptr::write_volatile(bp.add(1004) as *mut u32, a1);
        core::ptr::write_volatile(0x1423B204 as *mut u8, a0 as u8);
        core::ptr::write_volatile(bp.add(1011) as *mut u8, a0 as u8);
        ext_081e640c(0xF333, frame_addr.wrapping_add(992).wrapping_add(0x13), 1, a3);
        ext_0830a0c0(1, frame_addr.wrapping_add(992).wrapping_add(0x14), 1, a3);
        let cell = core::ptr::read_volatile(bp.add(1012) as *const u32);
        core::ptr::write_volatile(bp.add(992) as *mut u32, cell);
        let tail = core::ptr::read_volatile(bp.add(1004) as *const u32);
        ext_08309260(0x08339008, 0x060B4A4E, 2, tail);
        1
    }
}
