//! SABOTAGE B (Task IR ABI verification): the entry is
//! missing #[no_mangle], so rustc emits a mangled symbol
//! and no .text.fn_081ecfe8 section exists. The chain
//! must refuse the candidate loudly (it does: the VMA
//! link raises "section .text.fn_081ecfe8 empty after
//! VMA link"), never adjudicate whatever it finds.

#![no_std]

extern "C" {
    fn ext_0823ac40(a0: u32, a1: u32, a2: u32, a3: u32) -> u32;
}

pub extern "C" fn fn_081ecfe8(a0: u32, a1: u32, a2: u32, a3: u32) -> u32 {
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
