#ifndef AIROHA_TARGETS_H
#define AIROHA_TARGETS_H

#include <stdint.h>
#include <stddef.h>

/* ============================================================================
 * Verified Airoha AB1571AM CM4 Flash Symbols for:
 *   - TARGET_865: AirPods Pro 3 V7 TB (V310.1.865.10)
 *   - TARGET_705: AirPods Pro 2 V5.3 TB (V310.1.705.59)
 *   - TARGET_605 / TARGET_S605: AirPods 4 V3 TB (V310.1.605.27)
 * ============================================================================ */

#if defined(TARGET_705)
  #define L2CAP_EDR_USER_LIST_ADDR  0x1424102Au
  #define BLE_ADV_PAYLOAD_BUF_ADDR  0x14208513u
  #define STOCK_ENC_KEY_FLASH_ADDR  0x0830FEC6u

  #define ADDR_AES_ENCRYPT          0x081FC59Cu
  #define ADDR_GEN_RANDOM           0x081FC4DCu
  #define ADDR_NVKEY_READ           0x081E63D8u
  #define ADDR_NVKEY_WRITE          0x081E6404u
  #define ADDR_MALLOC               0x08301528u
  #define ADDR_GET_LOCAL_BDADDR     0x08273BF0u
  #define ADDR_FIND_ACL_HANDLE      0x082714ECu
  #define ADDR_BT_ALLOC_PKT         0x0827DD68u
  #define ADDR_L2CAP_SEND_FIXED     0x08276C2Cu
  #define ADDR_L2CAP_WRITE_U32LE    0x0827DDB4u
  #define ADDR_NEWTON_SEND_AACP     0x08256A08u
  #define ADDR_NEWTON_SUB_INIT      0x0825A720u
  #define ADDR_ORIG_GET_LINK_KEY    0x0821E64Cu
  #define ADDR_AWS_SYNC_SEND        0x08256E5Cu
  #define ADDR_BLE_SET_RAND_ADDR    0x0826FF54u

  /* (S) stem-swipe volume memory hooks (catalogue §15.4; §14.4 as
   * corrected): the stock per-host volume-level record read and the
   * level-default getter, the three eligibility gates the reference
   * applies (device-manager lookup, DID record fetch, AACP peer
   * predicate) and the stock maximum-level function the getter path
   * is bounded by. Call sites are in targets.json (record read BL,
   * getter BL). */
  #define ADDR_ORIG_VOL_READ         0x08218F48u
  #define ADDR_ORIG_VOL_GETTER       0x08219188u
  #define ADDR_VOL_GATE_DM           0x0821ECE8u
  #define ADDR_VOL_GATE_DID          0x0821F934u
  #define ADDR_VOL_GATE_PEER         0x08256778u
  #define ADDR_VOL_LEVEL_MAX        0x08225E4Cu

  #define ADDR_AACP_FREE_EXIT       0x082573CCu
  #define ADDR_AACP_UNK_RESUME      0x0825752Au
  #define ADDR_AACP_UNK_FMT         0x060B6DCAu
  #define ADDR_AWS_RX_RESUME        0x08258520u

  /* DID audit (design P5): the SDP PnP attribute table holds TWO
   * records. The full record (name "PnP Information", language bases)
   * already presents VendorId 0x004C (Apple; value element at
   * 0x0832128A) with ProductId 0x2014. A second minimal record (DID
   * attrs only) still presents the Airoha stack default VendorId
   * 0x0094 (Airoha Technology Corp.), ProductId 0x0004 — its value
   * element `09 00 94` sits at 0x08321287, so the byte to change is: */
  #define DID_LEGACY_VENDOR_BYTE_ADDR 0x08321289u /* 0x94 -> 0x4C */
#elif defined(TARGET_605) || defined(TARGET_S605)
  #define L2CAP_EDR_USER_LIST_ADDR  0x1424100Au
  #define BLE_ADV_PAYLOAD_BUF_ADDR  0x14207F13u
  #define STOCK_ENC_KEY_FLASH_ADDR  0x08313DE2u

  #define ADDR_AES_ENCRYPT          0x081FD0BCu
  #define ADDR_GEN_RANDOM           0x081FCFFCu
  #define ADDR_NVKEY_READ           0x081E6418u
  #define ADDR_NVKEY_WRITE          0x081E6444u
  #define ADDR_MALLOC               0x083055A8u
  #define ADDR_GET_LOCAL_BDADDR     0x08275D50u
  #define ADDR_FIND_ACL_HANDLE      0x0827364Cu
  #define ADDR_BT_ALLOC_PKT         0x0827FEC8u
  #define ADDR_L2CAP_SEND_FIXED     0x08278D8Cu
  #define ADDR_L2CAP_WRITE_U32LE    0x0827FF14u
  #define ADDR_NEWTON_SEND_AACP     0x08258A70u
  #define ADDR_NEWTON_SUB_INIT      0x0825C87Cu
  #define ADDR_ORIG_GET_LINK_KEY    0x0821F16Cu
  #define ADDR_AWS_SYNC_SEND        0x08258EC4u
  #define ADDR_BLE_SET_RAND_ADDR    0x082720B4u

  /* (S) stem-swipe volume memory hooks (catalogue §15.4): see the
   * TARGET_705 note. */
  #define ADDR_ORIG_VOL_READ         0x08219A68u
  #define ADDR_ORIG_VOL_GETTER       0x08219CA8u
  #define ADDR_VOL_GATE_DM           0x0821F808u
  #define ADDR_VOL_GATE_DID          0x08220454u
  #define ADDR_VOL_GATE_PEER         0x082587E0u
  #define ADDR_VOL_LEVEL_MAX        0x08226978u

  #define ADDR_AACP_FREE_EXIT       0x08259434u
  #define ADDR_AACP_UNK_RESUME      0x08259594u
  #define ADDR_AACP_UNK_FMT         0x060B8E18u
  #define ADDR_AWS_RX_RESUME        0x0825A564u
#else /* TARGET_865 */
  #define L2CAP_EDR_USER_LIST_ADDR  0x1424150Eu
  #define BLE_ADV_PAYLOAD_BUF_ADDR  0x14208183u
  #define STOCK_ENC_KEY_FLASH_ADDR  0x08317FCAu

  #define ADDR_AES_ENCRYPT          0x081FC5BCu
  #define ADDR_GEN_RANDOM           0x081FC4FCu
  #define ADDR_NVKEY_READ           0x081E63E0u
  #define ADDR_NVKEY_WRITE          0x081E640Cu
  #define ADDR_MALLOC               0x083096B0u
  #define ADDR_GET_LOCAL_BDADDR     0x08277978u
  #define ADDR_FIND_ACL_HANDLE      0x08275274u
  #define ADDR_BT_ALLOC_PKT         0x08281AF0u
  #define ADDR_L2CAP_SEND_FIXED     0x0827A9B4u
  #define ADDR_L2CAP_WRITE_U32LE    0x08281B3Cu
  #define ADDR_NEWTON_SEND_AACP     0x08259EF4u
  #define ADDR_NEWTON_SUB_INIT      0x0825E02Cu
  #define ADDR_ORIG_GET_LINK_KEY    0x0821E66Cu
  #define ADDR_AWS_SYNC_SEND        0x0825A348u
  #define ADDR_BLE_SET_RAND_ADDR    0x08273CDCu

  /* (S) stem-swipe volume memory hooks (catalogue §15.4): see the
   * TARGET_705 note. */
  #define ADDR_ORIG_VOL_READ         0x08218F68u
  #define ADDR_ORIG_VOL_GETTER       0x082191A8u
  #define ADDR_VOL_GATE_DM           0x0821ED08u
  #define ADDR_VOL_GATE_DID          0x0821F954u
  #define ADDR_VOL_GATE_PEER         0x08259C64u
  #define ADDR_VOL_LEVEL_MAX        0x08225E6Cu

  #define ADDR_AACP_FREE_EXIT       0x0825A90Cu
  #define ADDR_AACP_UNK_RESUME      0x0825AA76u
  #define ADDR_AACP_UNK_FMT         0x060B72E4u
  #define ADDR_AWS_RX_RESUME        0x0825BAE4u

  /* DID audit (design P5): see the TARGET_705 note. The full PnP
   * record already presents VendorId 0x004C (Apple; value element at
   * 0x0832938E) with ProductId 0x2027; the minimal second record
   * presents Airoha's 0x0094 (value element `09 00 94` at
   * 0x0832938B), so the byte to change is: */
  #define DID_LEGACY_VENDOR_BYTE_ADDR 0x0832938Du /* 0x94 -> 0x4C */
#endif

#define NVKEY_MAGIC_PAIRING 0xFC20u /* Verified unused NVKEY ID in both 865 & 705 */
#define MP_CID              0x0030u /* Apple MagicPairing Fixed Channel */
#define MP_AWS_EVENT_ID     0x5Au   /* Custom AWS Partner sync event ID */

typedef struct {
    uint8_t *buffer;
    uint32_t length;
} bt_os_layer_aes_buffer_t;

typedef struct __attribute__((packed)) {
    void     *next;
    uint16_t  cid;
    void     *cb; /* Thumb pointer (addr | 1) */
} bt_l2cap_fixed_node_t;

typedef struct __attribute__((packed)) {
    uint16_t  handle;
    uint16_t  cid;
    uint8_t  *payload;
    uint16_t  length;
} bt_l2cap_fixed_ind_t;

typedef struct __attribute__((packed)) {
    uint8_t address[6];  /* Remote BD_ADDR (LSB-first) */
    uint8_t key[16];     /* 16-byte BR/EDR Link Key */
    uint8_t key_type;    /* 0x05 = Authenticated Combination Key; 0xFF = invalid */
    uint8_t pad;
} bt_gap_link_key_ind_t;

typedef void bt_acl_t; /* conn + 0x16 = uint16 handle, conn + 0x23 = uint8 remote_bdaddr[6] */

static inline uint8_t *bt_acl_remote_addr(bt_acl_t *conn) {
    return ((uint8_t *)conn) + 0x23;
}

#define FN_THUMB(ret, addr, ...) ((ret (*)(__VA_ARGS__))((uintptr_t)(addr) | 1u))

#define fw_aes_encrypt       FN_THUMB(void,     ADDR_AES_ENCRYPT,       bt_os_layer_aes_buffer_t *, bt_os_layer_aes_buffer_t *, bt_os_layer_aes_buffer_t *)
#define fw_gen_random        FN_THUMB(void,     ADDR_GEN_RANDOM,        uint8_t *, uint32_t)
#define fw_nvkey_read        FN_THUMB(int32_t,  ADDR_NVKEY_READ,        uint16_t, uint8_t *, uint32_t *)
#define fw_nvkey_write       FN_THUMB(int32_t,  ADDR_NVKEY_WRITE,       uint16_t, const uint8_t *, uint32_t)
#define fw_malloc            FN_THUMB(void *,   ADDR_MALLOC,            uint32_t)
#define fw_get_local_bdaddr  FN_THUMB(const uint8_t *, ADDR_GET_LOCAL_BDADDR, void)
#define fw_find_acl_handle   FN_THUMB(bt_acl_t *, ADDR_FIND_ACL_HANDLE, uint16_t)
#define fw_bt_alloc_pkt      FN_THUMB(uint8_t *, ADDR_BT_ALLOC_PKT,     uint8_t, uint16_t)
#define fw_l2cap_send_fixed  FN_THUMB(int32_t,  ADDR_L2CAP_SEND_FIXED,  bt_acl_t *, uint16_t, uint8_t *, uint16_t, uint8_t)
#define fw_l2cap_write_u32le FN_THUMB(void,     ADDR_L2CAP_WRITE_U32LE, uint8_t *, uint32_t)
#define fw_newton_send_aacp  FN_THUMB(void,     ADDR_NEWTON_SEND_AACP,  uint8_t, const uint8_t *, uint16_t)
#define fw_newton_sub_init   FN_THUMB(void,     ADDR_NEWTON_SUB_INIT,   void)
#define fw_orig_get_link_key FN_THUMB(void,     ADDR_ORIG_GET_LINK_KEY, bt_gap_link_key_ind_t *)
#define fw_orig_vol_read      FN_THUMB(uint32_t, ADDR_ORIG_VOL_READ,    const uint8_t *, uint8_t *, uint32_t)
#define fw_orig_vol_getter    FN_THUMB(uint32_t, ADDR_ORIG_VOL_GETTER,  uint32_t, const uint8_t *)
#define fw_vol_gate_dm        FN_THUMB(uint32_t, ADDR_VOL_GATE_DM,      const uint8_t *, uint32_t, uint32_t)
#define fw_vol_gate_did       FN_THUMB(uint32_t, ADDR_VOL_GATE_DID,     const uint8_t *, uint8_t *)
#define fw_vol_gate_peer      FN_THUMB(uint32_t, ADDR_VOL_GATE_PEER,    const uint8_t *, uint32_t)
#define fw_vol_level_max     FN_THUMB(uint32_t, ADDR_VOL_LEVEL_MAX,   void)
#define fw_aws_sync_send     FN_THUMB(void,     ADDR_AWS_SYNC_SEND,     uint8_t, const void *, uint16_t)
#define fw_ble_set_rand_addr FN_THUMB(void,     ADDR_BLE_SET_RAND_ADDR, const uint8_t *)

/* Crypto primitives in siv_crypto.c */
void mp_memcpy(void *dst, const void *src, size_t n);
void mp_memset(void *dst, uint8_t val, size_t n);
int  mp_memcmp(const void *a, const void *b, size_t n);
int  mp_is_all_zero(const uint8_t *buf, size_t n);

void mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);
void mp_kdf1_ratchet(uint8_t key[16], uint32_t steps);
void mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]);
void mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]);
void mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]);

void mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct);
int  mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt);

#endif /* AIROHA_TARGETS_H */
