#![no_std]
#[no_mangle]
pub extern "C" fn probe_index_array_masked(seed: u32, i: u32, _a2: u32, _a3: u32) -> u32 {
    let mut arr = [0u8; 16];
    arr[3] = seed as u8;
    arr[(i & 15) as usize] as u32
}
