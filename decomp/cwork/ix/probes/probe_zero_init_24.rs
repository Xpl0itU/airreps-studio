#![no_std]
#[no_mangle]
pub extern "C" fn probe_zero_init_24(v: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let mut arr = [0u8; 24];
    arr[15] = v as u8;
    arr.iter().fold(0u32, |acc, b| acc.wrapping_add(*b as u32))
}
