/* airoha_targets.h - Fast Pair module: verified stock entry points.
 *
 * Every address below is verified, per model, in Task JZ
 * (decomp/cwork/RESULTS-JZ.md):
 *  - entries marked (MP) are the MagicPairing module's verified
 *    entries, carried over from src/magicpairing/airoha_targets.h;
 *  - entries marked (JZ gate 3) were ABI-verified on the emulator
 *    against published test vectors on S865 and located on S705 /
 *    S605 by K-table / curve-constant scans plus byte-identical
 *    prologue shape checks (their behaviour proof follows their
 *    own harness runs, per the plan's Phase 1 gate);
 *  - entries marked (JZ gate 1/2) were driven live on the emulator
 *    on S865 and located on the other models by name-literal and
 *    shape evidence.
 * A wrapper over an unverified entry does not ship.
 */
#ifndef FP_AIROHA_TARGETS_H
#define FP_AIROHA_TARGETS_H

#include <stdint.h>
#include <stddef.h>

#if defined(TARGET_705)
  #define FP_ADDR_AES_ENCRYPT       0x081FC59Cu /* (MP) */
  #define FP_ADDR_AES_DECRYPT       0x081FC5A2u /* (JZ gate 3) = encrypt + 6, mode halfword 0x2300 */
  #define FP_ADDR_GEN_RANDOM        0x081FC4DCu /* (MP) */
  #define FP_ADDR_NVKEY_READ        0x081E63D8u /* (MP) */
  #define FP_ADDR_NVKEY_WRITE       0x081E6404u /* (MP) */
  #define FP_ADDR_MALLOC            0x08301528u /* (MP) */
  #define FP_ADDR_GET_LOCAL_BDADDR  0x08273BF0u /* (MP) */
  #define FP_ADDR_AWS_SYNC_SEND     0x08256E5Cu /* (MP) */
  #define FP_ADDR_BLE_SET_RAND_ADDR 0x0826FF54u /* (MP) */
  #define FP_ADDR_SHA256_UPDATE     0x0823C544u /* (JZ gate 3) */
  #define FP_ADDR_SHA256_FINAL      0x0823C5BEu /* (JZ gate 3) */
  #define FP_ADDR_UECC_GET_CURVE    0x081FBFA0u /* (JZ gate 3) P-256 getter */
  #define FP_ADDR_UECC_MAKE_KEY     0x081FBFA8u /* (JZ gate 3) */
  #define FP_ADDR_UECC_SHARED_SECRET 0x081FC02Cu /* (JZ gate 3) */
  #define FP_ADDR_GATTS_HANDLER     0x082065A0u /* (JZ gate 2) bt_gatts_service_get_attribute_value */
  #define FP_ADDR_ADV_ALLOCATE      0x08270A00u /* (JZ gate 1) bt_gap_le_allocate_adv_set */
  #define FP_ADDR_GAP_CTX           0x14241034u /* (KX item 3) GAP context base */
  #define FP_ADDR_DESC_SERVICE_DECL 0x083240FDu /* (KX item 1) stock 0x2800 type descriptor, thumb-bit form as stored in attribute records */
  #define FP_ADDR_DESC_CHAR_DECL    0x0832408Du /* (KX item 1) stock 0x2803 type descriptor, thumb-bit form */
#elif defined(TARGET_605) || defined(TARGET_S605)
  #define FP_ADDR_AES_ENCRYPT       0x081FD0BCu /* (MP) */
  #define FP_ADDR_AES_DECRYPT       0x081FD0C2u /* (JZ gate 3) = encrypt + 6, mode halfword 0x2300 */
  #define FP_ADDR_GEN_RANDOM        0x081FCFFCu /* (MP) */
  #define FP_ADDR_NVKEY_READ        0x081E6418u /* (MP) */
  #define FP_ADDR_NVKEY_WRITE       0x081E6444u /* (MP) */
  #define FP_ADDR_MALLOC            0x083055A8u /* (MP) */
  #define FP_ADDR_GET_LOCAL_BDADDR  0x08275D50u /* (MP) */
  #define FP_ADDR_AWS_SYNC_SEND     0x08258EC4u /* (MP) */
  #define FP_ADDR_BLE_SET_RAND_ADDR 0x082720B4u /* (MP) */
  #define FP_ADDR_SHA256_UPDATE     0x0823DE70u /* (JZ gate 3) */
  #define FP_ADDR_SHA256_FINAL      0x0823DEEAu /* (JZ gate 3) */
  #define FP_ADDR_UECC_GET_CURVE    0x081FCAC0u /* (JZ gate 3) P-256 getter */
  #define FP_ADDR_UECC_MAKE_KEY     0x081FCAC8u /* (JZ gate 3) */
  #define FP_ADDR_UECC_SHARED_SECRET 0x081FCB4Cu /* (JZ gate 3) */
  #define FP_ADDR_GATTS_HANDLER     0x082070C0u /* (JZ gate 2) bt_gatts_service_get_attribute_value */
  #define FP_ADDR_ADV_ALLOCATE      0x08272B60u /* (JZ gate 1) bt_gap_le_allocate_adv_set */
  #define FP_ADDR_GAP_CTX           0x14241014u /* (KX item 3) GAP context base */
  #define FP_ADDR_DESC_SERVICE_DECL 0x08328019u /* (KX item 1) stock 0x2800 type descriptor, thumb-bit form as stored in attribute records */
  #define FP_ADDR_DESC_CHAR_DECL    0x08327FA9u /* (KX item 1) stock 0x2803 type descriptor, thumb-bit form */
#else /* TARGET_865 */
  #define FP_ADDR_AES_ENCRYPT       0x081FC5BCu /* (MP) */
  #define FP_ADDR_AES_DECRYPT       0x081FC5C2u /* (JZ gate 3) = encrypt + 6, mode halfword 0x2300 */
  #define FP_ADDR_GEN_RANDOM        0x081FC4FCu /* (MP) */
  #define FP_ADDR_NVKEY_READ        0x081E63E0u /* (MP) */
  #define FP_ADDR_NVKEY_WRITE       0x081E640Cu /* (MP) */
  #define FP_ADDR_MALLOC            0x083096B0u /* (MP) */
  #define FP_ADDR_GET_LOCAL_BDADDR  0x08277978u /* (MP) */
  #define FP_ADDR_AWS_SYNC_SEND     0x0825A348u /* (MP) */
  #define FP_ADDR_BLE_SET_RAND_ADDR 0x08273CDCu /* (MP) */
  #define FP_ADDR_SHA256_UPDATE     0x0823C564u /* (JZ gate 3) */
  #define FP_ADDR_SHA256_FINAL      0x0823C5DEu /* (JZ gate 3) */
  #define FP_ADDR_UECC_GET_CURVE    0x081FBFC0u /* (JZ gate 3) P-256 getter */
  #define FP_ADDR_UECC_MAKE_KEY     0x081FBFC8u /* (JZ gate 3) */
  #define FP_ADDR_UECC_SHARED_SECRET 0x081FC04Cu /* (JZ gate 3) */
  #define FP_ADDR_GATTS_HANDLER     0x082065C0u /* (JZ gate 2) bt_gatts_service_get_attribute_value */
  #define FP_ADDR_ADV_ALLOCATE      0x08274788u /* (JZ gate 1) bt_gap_le_allocate_adv_set */
  #define FP_ADDR_GAP_CTX           0x14241518u /* (JZ gate 1) GAP context base */
  #define FP_ADDR_DESC_SERVICE_DECL 0x0832C201u /* (KX item 1) stock 0x2800 type descriptor, thumb-bit form as stored in attribute records */
  #define FP_ADDR_DESC_CHAR_DECL    0x0832C191u /* (KX item 1) stock 0x2803 type descriptor, thumb-bit form */
#endif

#define FN_THUMB(ret, addr, ...) ((ret (*)(__VA_ARGS__))((uintptr_t)(addr) | 1u))

/* Stock platform services (MagicPairing conventions). */
#define fw_nvkey_read        FN_THUMB(int32_t,  FP_ADDR_NVKEY_READ,        uint16_t, uint8_t *, uint32_t *)
#define fw_nvkey_write       FN_THUMB(int32_t,  FP_ADDR_NVKEY_WRITE,       uint16_t, const uint8_t *, uint32_t)
#define fw_gen_random        FN_THUMB(void,     FP_ADDR_GEN_RANDOM,        uint8_t *, uint32_t)
#define fw_malloc            FN_THUMB(void *,   FP_ADDR_MALLOC,            uint32_t)
#define fw_get_local_bdaddr  FN_THUMB(const uint8_t *, FP_ADDR_GET_LOCAL_BDADDR, void)
#define fw_aws_sync_send     FN_THUMB(void,     FP_ADDR_AWS_SYNC_SEND,     uint8_t, const void *, uint16_t)
#define fw_ble_set_rand_addr FN_THUMB(void,     FP_ADDR_BLE_SET_RAND_ADDR, const uint8_t *)

/* Stock AES-128 driver (bt_os_layer). ABI: three {ptr, len}
 * descriptors called as (out, in, key); the out buffer is 32
 * bytes. The transform itself runs in a hardware DMA crypto
 * engine; the driver entries and their descriptor consumption are
 * verified to that boundary in RESULTS-JZ gate 3. There is no
 * software AES in the image. */
typedef struct {
    uint8_t *buffer;
    uint32_t length;
} fp_aes_buffer_t;
#define fw_aes_encrypt FN_THUMB(void, FP_ADDR_AES_ENCRYPT, fp_aes_buffer_t *, fp_aes_buffer_t *, fp_aes_buffer_t *)
#define fw_aes_decrypt FN_THUMB(void, FP_ADDR_AES_DECRYPT, fp_aes_buffer_t *, fp_aes_buffer_t *, fp_aes_buffer_t *)

/* Stock SHA-256 (RESULTS-JZ gate 3). Context layout pinned on the
 * emulator: +0x00 total length lo, +0x04 total length hi, +0x08
 * state[8] as little-endian words, +0x28 block buffer[64], and a
 * trailing word at +0x68; the context is 0x6C bytes. There is NO
 * Init entry and no H0 table in the image: callers initialise the
 * state inline (fp_sha256_init in fastpair_crypto.c does, with the
 * FIPS 180-4 constants, and gate 3 verified the results against
 * hashlib). Update returns 0 on success; Final writes 32 bytes.
 * Runtime dependency: the compression core scrubs its frame via a
 * wipe-handler pointer in a RAM cell that stock crypto init
 * populates on a booted device (gate 3 evidence).
 * The +0x68 word is load-bearing (JZ battery finding): the stock
 * Final reads it after the padding compression and SKIPS copying
 * the last state word (digest bytes 28..31) when it is nonzero.
 * Gate 3's harness context sat in zeroed memory, so the word read
 * as zero there; the module keeps it as an owned, zeroed field. */
typedef struct {
    uint32_t total_lo;
    uint32_t total_hi;
    uint32_t state[8];
    uint8_t  block[64];
    uint32_t final_gate; /* +0x68: must stay 0 (see above) */
} fp_sha256_ctx_t; /* exactly 0x6C bytes: the pinned layout */
#define fw_sha256_update FN_THUMB(int32_t, FP_ADDR_SHA256_UPDATE, fp_sha256_ctx_t *, const uint8_t *, uint32_t)
#define fw_sha256_final  FN_THUMB(int32_t, FP_ADDR_SHA256_FINAL,  fp_sha256_ctx_t *, uint8_t *)

/* Stock uECC secp256r1 (RESULTS-JZ gate 3). All key/secret byte
 * strings at this boundary are BIG-endian (the Bluetooth SMP
 * convention). The curve descriptor comes from the getter; the
 * module never hardcodes it. Measured stock guard: shared_secret
 * returns 0 when the result point would equal the peer point or
 * its negation (private scalar 1 or n-1) - a contributory-behaviour
 * rejection, probability ~2^-255 for real keys. */
#define fw_uecc_get_curve     FN_THUMB(const void *, FP_ADDR_UECC_GET_CURVE, void)
#define fw_uecc_make_key      FN_THUMB(int, FP_ADDR_UECC_MAKE_KEY, uint8_t *, uint8_t *, const void *)
#define fw_uecc_shared_secret FN_THUMB(int, FP_ADDR_UECC_SHARED_SECRET, const uint8_t *, const uint8_t *, uint8_t *, const void *)

/* Stock GATTS manager message handler (RESULTS-JL E2, RESULTS-JZ
 * gate 2). Called as (message_id, subcode = 0, descriptor):
 * 0x1000000a registers (descriptor: u16 start handle at +0, u8 at
 * +2 copied into a free slot of the RAM slot table), 0x1000000d
 * unregisters (u16 handle at descriptor +1). */
#define FP_GATTS_MSG_REGISTER   0x1000000Au
#define FP_GATTS_MSG_UNREGISTER 0x1000000Du
#define fw_gatts_message FN_THUMB(int32_t, FP_ADDR_GATTS_HANDLER, uint32_t, uint32_t, const void *)

/* Stock BLE advertising-set allocator (RESULTS-JZ gate 1). The
 * full calling contract (GAP context fields, the one-request-at-
 * a-time precondition, the get-or-create semantics, the error
 * family) is recorded in RESULTS-JZ gate 1. Phase 2 wiring calls
 * this; the Phase 1 core declares the wrapper so the seam is
 * source, not intention. */
#define fw_adv_allocate_set FN_THUMB(int32_t, FP_ADDR_ADV_ALLOCATE, uint32_t, uint32_t, uint32_t, const void *, const void *, const void *, const void *)

/* GAP context field the allocator's one-request-at-a-time
 * precondition reads (RESULTS-JZ gate 1, RESULTS-KX gate 1b):
 * the pending-request cell at GAP ctx + 0x124 must be 0 before
 * fw_adv_allocate_set is entered, or the allocator itself
 * returns 0x03FFFFF4. fp_adv_acquire checks it first and
 * reports busy WITHOUT entering the allocator (gate 1b). */
#define FP_GAP_PENDING_OFFSET 0x124u

#endif /* FP_AIROHA_TARGETS_H */
