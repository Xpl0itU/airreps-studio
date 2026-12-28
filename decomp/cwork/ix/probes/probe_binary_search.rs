#![no_std]
#[no_mangle]
pub extern "C" fn probe_binary_search(key: u32, _a1: u32, _a2: u32, _a3: u32) -> u32 {
    let arr: [u32; 8] = [1, 3, 5, 7, 9, 11, 13, 15];
    match arr.binary_search(&key) {
        Ok(i) => i as u32,
        Err(i) => 0x100 + i as u32,
    }
}
