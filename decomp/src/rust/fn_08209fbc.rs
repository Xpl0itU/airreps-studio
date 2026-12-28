//! S865 stock function at 0x08209fbc — Rust port (Task IR)
//! of the Task IJ readability rewrite in
//! `src/app/0820/app_fn_08209fbc.c`. Behaviour transcribed
//! statement by statement; proof is the fw-opt adjudication
//! of this source through fw_opt_driver_rs.py (see
//! RESULTS-IR / adjudication-ir.json).

#![no_std]

extern "C" {
    fn ext_08209388(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_082096c0(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_082096f4(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08209c20(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0820c178(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0820c17c(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_0820c180(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_081fa5c8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
    fn ext_08309260(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_08209fbc(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
    // FFI calls throughout: the chain binds each ext_ name
    // to the stock callee; calling them is the unsafe
    // boundary. Volatile accesses mirror the C's exactly.
    let v = unsafe { ext_0820c178(a0, a1, a2, a3) };
    let v = unsafe { ext_081fa5c8(v, a1, a2, a3) };
    if v == 1 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606C9DF, 0, a3) };
        unsafe { ext_0820c17c(r, 0x0606C9DF, 0, a3) };
        return v;
    }
    let bit = (unsafe { core::ptr::read_volatile((0x142329EC + 36) as *const u16) }
        as u32)
        & 1;
    if bit != 0 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606CA38, 0, a3) };
        unsafe { ext_0820c17c(r, 0x0606CA38, 0, a3) };
        return 2;
    }
    let obj: u32 = 0x142329B8;
    let t = unsafe { ext_0820c180(obj, bit, 8, a3) };
    unsafe {
        core::ptr::write_volatile((obj + 4) as *mut u32, 0x08209F6D);
        core::ptr::write_volatile((obj + 2) as *mut u8, a0 as u8);
    }
    let t2 = unsafe { ext_08209c20(t, bit, 8, 0x08209F6D) };
    let mut flag: u32;
    let mut x3: u32 = 0x08209F6D;
    if t2 != 0 {
        flag = ((unsafe { core::ptr::read_volatile(0x1423298A as *const u16) }
            as u32)
            ^ 1)
            & 1;
        x3 = 0x1423298A;
    } else {
        let t3 = unsafe { ext_08209388(t2, bit, 8, 0x08209F6D) };
        flag = t3;
        if t3 != 0 {
            flag = ((unsafe { core::ptr::read_volatile(0x1423298A as *const u16) }
                as u32)
                ^ 1)
                & 1;
            x3 = 0x1423298A;
        } else {
            unsafe { ext_082096c0(t3, bit, 8, 0x08209F6D) };
        }
    }
    unsafe { ext_082096f4(a0, bit, 8, x3) };
    let b = unsafe { core::ptr::read_volatile((obj + 1) as *const u8) } as u32;
    let mut last: u32 = 1;
    if b != 0 {
        unsafe { core::ptr::write_volatile(obj as *mut u8, 1) };
        last = 0;
    }
    if flag != 0 && last != 0 {
        let r = unsafe { ext_08309260(0x08338CA4, 0x0606CA80, 0, last) };
        unsafe { ext_0820c17c(r, 0x0606CA80, 0, last) };
        return 0;
    }
    let h = unsafe { core::ptr::read_volatile((0x142329EC + 36) as *const u16) }
        as u32;
    let hv = h | 1;
    unsafe {
        core::ptr::write_volatile((0x142329EC + 36) as *mut u16, hv as u16)
    };
    let r = unsafe { ext_08309260(0x08338CA4, 0x0606CAC7, 0, hv) };
    unsafe { ext_0820c17c(r, 0x0606CAC7, 0, hv) };
    0xB
}
