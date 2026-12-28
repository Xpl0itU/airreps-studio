//! SABOTAGE A (Task IR ABI verification): the entry takes
//! a u64 first parameter. Under AAPCS that shifts every
//! later argument (a1 lands in r2, a2 in r3, a3 on the
//! stack), so the harness's (r0..r3) call contract is
//! violated. This must FAIL the differential loudly; a
//! pass here would convict the pipeline, not the port.

#![no_std]

extern "C" {
    fn ext_0823ac40(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

#[no_mangle]
pub extern "C" fn fn_081ecfe8(a0: u64, a1: u32, a2: u32, a3: u32) -> u32 {
    let a0 = a0 as u32;
    if a0 == 0 || a1 == 0 || a2 == 0 {
        return 3;
    }
    if a3 != 0 {
        return 2;
    }
    let ret = unsafe { ext_0823ac40(a0, a1, a2, a3) };
    if ret != 0 {
        return 1;
    }
    let p = a2 as *mut u32;
    unsafe {
        let w = core::ptr::read_volatile(p);
        core::ptr::write_volatile(p, w.wrapping_sub(0x1000));
    }
    0
}
