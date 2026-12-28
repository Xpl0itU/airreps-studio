#![no_std]
#[no_mangle]
pub extern "C" fn probe_fill(v: u32, n: u32, _a2: u32, _a3: u32) -> u32 {
    let mut arr = [0u8; 32];
    arr.fill(v as u8);
    arr[(n & 31) as usize] as u32 + arr[31] as u32
}
