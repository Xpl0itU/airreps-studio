#ifndef AB1561M_TARGETS_H
#define AB1561M_TARGETS_H

#include <stdint.h>
#include <stddef.h>

/* ============================================================================
 * Verified Airoha AB1561M Single-Unit AirPods Max Flash & DRAM Symbol Tables
 *   - TARGET_H230:    H230 AirPods Max V3P (V152.6.230.5), MP VMA 0x28131000
 *   - TARGET_H20_126: H20  AirPods Max V2  (V152.6.20.126), MP VMA 0x28135000
 *   - TARGET_H20_125: H20  AirPods Max V2  (V152.6.20.125), MP VMA 0x28135000
 *     (H20 .125 and .126 share 100% identical mover[1] executable code.)
 * ============================================================================ */

#define NVKEY_MAGIC_PAIRING         0xFC20u /* Verified 0 stock refs on H230 & H20 */
#define MP_CID                      0x0030u /* Apple MagicPairing L2CAP Fixed Channel */
#define MP_MSG_MORE_DATA            0x0601u /* Airoha Stream MESSAGE_MORE_DATA */

#if defined(TARGET_H230)

/* Boot-zeroed 48-byte DRAM anchor (stage-1 loader .bss start 0x0450C140 -> 0x0450C110) */
#define MP_ANCHOR_DRAM_ADDR         0x0450C110u

/* Verified RAM globals */
#define LOCAL_BDADDR_RAM_ADDR       0x04501DD0u /* 6-byte LSB-first BR/EDR local BD_ADDR */
#define BLE_ADV_BUF_RAM_ADDR        0x0450CDB0u /* 31-byte Apple BLE ADV buffer */
#define BLE_ADV_HANDLER_ADDR        0x280F8168u /* Stock Apple BLE ADV Handler */
#define STOCK_ADV_KEY_LE_ADDR       0x280F7E00u /* Stock reversed 16B BLE ADV key */

/* Verified L2CAP fixed & dynamic channel tables */
#define L2CAP_HDLR_MAIN_ADDR        0x280FC2A0u /* CID 1 (id=12), 4 (id=13), 6 (id=11) */
#define L2CAP_HDLR_CID2_ADDR        0x280FCCE4u /* CID 2 (id=0) */
#define L2CAP_HDLR_CID5_ADDR        0x280FCCE8u /* CID 5 (id=0) */
#define L2CAP_HDLR_CID35_ADDR       0x280FD438u /* CID 35 (id=0) */
#define L2CAP_HDLR_CID8_9_ADDR      0x280FD450u /* CID 8 (id=0), CID 9 (id=1) */
#define L2CAP_HDLR_CID36_ADDR       0x045029C0u /* CID 36 (id=0) */
#define L2CAP_DYN_SRC_TBL_ADDR      0x04501910u /* 0x0806D9CC dynamic table (+cid*44 +0x1FC/+0x208) */
#define L2CAP_DYN_SINK_TBL_ADDR     0x045025F0u /* 0x0806DAB4 dynamic table (15 * 44B) */
#define L2CAP_DYN_REMCID_TBL_ADDR   0x045019F8u /* 0x0806DE84 dynamic table (+cid*44 +254) */
#define L2CAP_DYN_MTU_TBL_ADDR      0x045019FCu /* 0x0806DF94 dynamic table (+cid*44 +254) */

/* Verified H230 Firmware Function Addresses */
#define ADDR_HW_TRNG_BYTES          0x280AD9B4u /* (uint8_t *dst, uint32_t len) */
#define ADDR_NVKEY_READ_FULL        0x280B61B8u /* (uint16_t id, void *buf, uint16_t len) -> uint16_t */
#define ADDR_NVKEY_WRITE_FULL       0x280B5F80u /* (uint16_t id, const void *buf, uint16_t len) -> int32_t */
#define ADDR_FW_MALLOC              0x04599804u /* (uint32_t size) -> void* (IRAM) */
#define ADDR_NEWTON_SEND_AACP       0x280205D0u /* (void *conn_ctx, uint16_t len, const uint8_t *buf) */
#define ADDR_SINK_CLAIM             0x280930E4u /* (void *sink, uint32_t extra) -> uint32_t */
#define ADDR_SINK_MAP               0x280E5A08u /* (void *sink) -> uint8_t* */
#define ADDR_SINK_FLUSH             0x280E5A20u /* (void *sink, uint32_t amount) -> int32_t */
#define ADDR_SOURCE_SIZE            0x280E5970u /* (void *src) -> uint16_t */
#define ADDR_SOURCE_MAP             0x280E5988u /* (void *src) -> const uint8_t* */
#define ADDR_SOURCE_DROP            0x280E59A0u /* (void *src, uint16_t amount) */
#define ADDR_STREAM_SINK_FROM_SRC   0x28093518u /* (void *src) -> void* */
#define ADDR_ACL_IDX_FROM_HANDLE    0x2806241Cu /* (uint16_t handle) -> uint8_t */
#define ADDR_REMOTE_BDADDR_BY_IDX   0x28062474u /* (uint8_t idx) -> const uint8_t* */
#define ADDR_HCI_SEND_CMD           0x2806AE3Cu /* (uint8_t src, uint16_t opcode, uint8_t len, const void *p) */
#define ADDR_BLE_SET_ADV_ENABLE     0x28068CFCu /* (void *handler, uint8_t enable) */
#define ADDR_BLE_ENCRYPT_REQ        0x28075AACu /* (void *cb, const uint8_t *key_le, const uint8_t *pt_le, uint32_t arg3) -> uint8_t */
#define ADDR_ORIG_LINKKEY_LOOKUP    0x28066018u /* (uint32_t addr_lo, uint32_t addr_hi, void *rec) -> uint16_t */

#elif defined(TARGET_H20_126) || defined(TARGET_H20_125)

/* Boot-zeroed 48-byte DRAM anchor (stage-1 loader .bss start 0x0450C180 -> 0x0450C150) */
#define MP_ANCHOR_DRAM_ADDR         0x0450C150u

/* Verified RAM globals */
#define LOCAL_BDADDR_RAM_ADDR       0x045018D0u /* 6-byte LSB-first BR/EDR local BD_ADDR */
#define BLE_ADV_BUF_RAM_ADDR        0x0450CDC0u /* 31-byte Apple BLE ADV buffer */
#define BLE_ADV_HANDLER_ADDR        0x280FA918u /* Stock Apple BLE ADV Handler */
#define STOCK_ADV_KEY_LE_ADDR       0x28102190u /* Stock reversed 16B BLE ADV key */

/* Verified L2CAP fixed & dynamic channel tables */
#define L2CAP_HDLR_MAIN_ADDR        0x280FEB40u /* CID 1 (id=12), 4 (id=13), 6 (id=11) */
#define L2CAP_HDLR_CID2_ADDR        0x280FF584u /* CID 2 (id=0) */
#define L2CAP_HDLR_CID5_ADDR        0x280FF588u /* CID 5 (id=0) */
#define L2CAP_HDLR_CID35_ADDR       0x280FFCA8u /* CID 35 (id=0) */
#define L2CAP_HDLR_CID8_9_ADDR      0x280FFCC0u /* CID 8 (id=0), CID 9 (id=1) */
#define L2CAP_HDLR_CID36_ADDR       0x045024B0u /* CID 36 (id=0) */
#define L2CAP_DYN_SRC_TBL_ADDR      0x04501410u /* 0x0806CA84 dynamic table (+cid*44 +0x1FC/+0x208) */
#define L2CAP_DYN_SINK_TBL_ADDR     0x045020F0u /* 0x0806CB6C dynamic table (15 * 44B) */
#define L2CAP_DYN_REMCID_TBL_ADDR   0x045014F8u /* 0x0806CF3C dynamic table (+cid*44 +254) */
#define L2CAP_DYN_MTU_TBL_ADDR      0x045014FCu /* 0x0806D04C dynamic table (+cid*44 +254) */

/* Verified H20 (.126 & .125) Firmware Function Addresses */
#define ADDR_HW_TRNG_BYTES          0x280B0EF4u /* (uint8_t *dst, uint32_t len) */
#define ADDR_NVKEY_READ_FULL        0x280B96F0u /* (uint16_t id, void *buf, uint16_t len) -> uint16_t */
#define ADDR_NVKEY_WRITE_FULL       0x280B94B8u /* (uint16_t id, const void *buf, uint16_t len) -> int32_t */
#define ADDR_FW_MALLOC              0x04599804u /* (uint32_t size) -> void* (IRAM) */
#define ADDR_NEWTON_SEND_AACP       0x280A4374u /* (void *conn_ctx, uint16_t len, const uint8_t *buf) */
#define ADDR_SINK_CLAIM             0x280952FCu /* (void *sink, uint32_t extra) -> uint32_t */
#define ADDR_SINK_MAP               0x280E90A0u /* (void *sink) -> uint8_t* */
#define ADDR_SINK_FLUSH             0x280E90B8u /* (void *sink, uint32_t amount) -> int32_t */
#define ADDR_SOURCE_SIZE            0x280E9008u /* (void *src) -> uint16_t */
#define ADDR_SOURCE_MAP             0x280E9020u /* (void *src) -> const uint8_t* */
#define ADDR_SOURCE_DROP            0x280E9038u /* (void *src, uint16_t amount) */
#define ADDR_STREAM_SINK_FROM_SRC   0x28095730u /* (void *src) -> void* */
#define ADDR_ACL_IDX_FROM_HANDLE    0x280615B4u /* (uint16_t handle) -> uint8_t */
#define ADDR_REMOTE_BDADDR_BY_IDX   0x2806160Cu /* (uint8_t idx) -> const uint8_t* */
#define ADDR_HCI_SEND_CMD           0x2806A004u /* (uint8_t src, uint16_t opcode, uint8_t len, const void *p) */
#define ADDR_BLE_SET_ADV_ENABLE     0x28067E94u /* (void *handler, uint8_t enable) */
#define ADDR_BLE_ENCRYPT_REQ        0x2807489Cu /* (void *cb, const uint8_t *key_le, const uint8_t *pt_le, uint32_t arg3) -> uint8_t */
#define ADDR_ORIG_LINKKEY_LOOKUP    0x280651B0u /* (uint32_t addr_lo, uint32_t addr_hi, void *rec) -> uint16_t */

#else
#error "Define TARGET_H230, TARGET_H20_126, or TARGET_H20_125"
#endif

#ifndef MP_HOST_TEST

#define FN_XT(ret, addr, ...) ((ret (*)(__VA_ARGS__))((uintptr_t)(addr)))

#define fw_trng_bytes       FN_XT(void,            ADDR_HW_TRNG_BYTES,        uint8_t *, uint32_t)
#define fw_nvkey_read       FN_XT(uint16_t,        ADDR_NVKEY_READ_FULL,      uint16_t, void *, uint16_t)
#define fw_nvkey_write      FN_XT(int32_t,         ADDR_NVKEY_WRITE_FULL,     uint16_t, const void *, uint16_t)
#define fw_malloc           FN_XT(void *,          ADDR_FW_MALLOC,            uint32_t)
#define fw_newton_send_aacp FN_XT(void,            ADDR_NEWTON_SEND_AACP,     void *, uint16_t, const uint8_t *)
#define fw_sink_claim       FN_XT(uint32_t,        ADDR_SINK_CLAIM,           void *, uint32_t)
#define fw_sink_map         FN_XT(uint8_t *,       ADDR_SINK_MAP,             void *)
#define fw_sink_flush       FN_XT(int32_t,         ADDR_SINK_FLUSH,           void *, uint32_t)
#define fw_source_size      FN_XT(uint16_t,        ADDR_SOURCE_SIZE,          void *)
#define fw_source_map       FN_XT(const uint8_t *, ADDR_SOURCE_MAP,           void *)
#define fw_source_drop      FN_XT(void,            ADDR_SOURCE_DROP,          void *, uint16_t)
#define fw_sink_from_src    FN_XT(void *,          ADDR_STREAM_SINK_FROM_SRC, void *)
#define fw_acl_idx          FN_XT(uint8_t,         ADDR_ACL_IDX_FROM_HANDLE,  uint16_t)
#define fw_remote_bdaddr    FN_XT(const uint8_t *, ADDR_REMOTE_BDADDR_BY_IDX, uint8_t)
#define fw_hci_send_cmd     FN_XT(void,            ADDR_HCI_SEND_CMD,         uint8_t, uint16_t, uint8_t, const void *)
#define fw_ble_set_adv_en   FN_XT(void,            ADDR_BLE_SET_ADV_ENABLE,   void *, uint8_t)
#define fw_ble_encrypt_req  FN_XT(uint8_t,         ADDR_BLE_ENCRYPT_REQ,      void *, const uint8_t *, const uint8_t *, uint32_t)
#define fw_orig_lk_lookup   FN_XT(uint16_t,        ADDR_ORIG_LINKKEY_LOOKUP,  uint32_t, uint32_t, void *)

static inline const uint8_t *fw_local_bdaddr(void) {
    return (const uint8_t *)(uintptr_t)LOCAL_BDADDR_RAM_ADDR;
}
static inline uint16_t fw_source_acl_handle(const void *src) {
    return *(const uint16_t *)((const uint8_t *)src + 54u);
}

#else /* MP_HOST_TEST: mock platform hooks implemented in test_magicpairing_host.c */

void           host_trng_bytes(uint8_t *dst, uint32_t len);
uint16_t       host_nvkey_read(uint16_t id, void *buf, uint16_t len);
int32_t        host_nvkey_write(uint16_t id, const void *buf, uint16_t len);
void          *host_malloc(uint32_t size);
void           host_newton_send_aacp(void *conn_ctx, uint16_t len, const uint8_t *buf);
uint32_t       host_sink_claim(void *sink, uint32_t extra);
uint8_t       *host_sink_map(void *sink);
int32_t        host_sink_flush(void *sink, uint32_t amount);
uint16_t       host_source_size(void *src);
const uint8_t *host_source_map(void *src);
void           host_source_drop(void *src, uint16_t amount);
void          *host_sink_from_src(void *src);
uint8_t        host_acl_idx(uint16_t handle);
const uint8_t *host_remote_bdaddr(uint8_t idx);
void           host_hci_send_cmd(uint8_t src, uint16_t opcode, uint8_t len, const void *p);
void           host_ble_set_adv_en(void *handler, uint8_t enable);
uint8_t        host_ble_encrypt_req(void *cb, const uint8_t *key_le, const uint8_t *pt_le, uint32_t arg3);
uint16_t       host_orig_lk_lookup(uint32_t addr_lo, uint32_t addr_hi, void *rec);
const uint8_t *host_local_bdaddr(void);
uint16_t       host_source_acl_handle(const void *src);
void          *host_anchor_ptr(void);

#define fw_trng_bytes       host_trng_bytes
#define fw_nvkey_read       host_nvkey_read
#define fw_nvkey_write      host_nvkey_write
#define fw_malloc           host_malloc
#define fw_newton_send_aacp host_newton_send_aacp
#define fw_sink_claim       host_sink_claim
#define fw_sink_map         host_sink_map
#define fw_sink_flush       host_sink_flush
#define fw_source_size      host_source_size
#define fw_source_map       host_source_map
#define fw_source_drop      host_source_drop
#define fw_sink_from_src    host_sink_from_src
#define fw_acl_idx          host_acl_idx
#define fw_remote_bdaddr    host_remote_bdaddr
#define fw_hci_send_cmd     host_hci_send_cmd
#define fw_ble_set_adv_en   host_ble_set_adv_en
#define fw_ble_encrypt_req  host_ble_encrypt_req
#define fw_orig_lk_lookup   host_orig_lk_lookup
#define fw_local_bdaddr     host_local_bdaddr
#define fw_source_acl_handle host_source_acl_handle

#endif /* MP_HOST_TEST */

/* Exported Xtensa MagicPairing hooks & crypto helpers */
void     mp_init_hook(void);
uint32_t mp_l2cap_info_type3_hook(uint32_t info_type, uint8_t *sp, uint32_t orig_dlen, const uint8_t *rx_pkt);
void    *mp_l2cap_get_src_handler(uint16_t cid, uint32_t *out_id);
void    *mp_l2cap_get_sink_handler(uint16_t cid, uint32_t *out_id);
uint16_t mp_l2cap_get_remote_cid(uint16_t cid);
uint16_t mp_l2cap_get_channel_mtu(uint16_t cid);
uint32_t mp_cid30_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext);
void     mp_aacp_send_0031_hook(void *conn_ctx, uint16_t orig_len, const uint8_t *orig_buf);
uint32_t mp_aacp_rx_hook(void *conn_ctx, const uint8_t *pkt, uint16_t len);
uint16_t mp_link_key_lookup_hook(uint32_t addr_lo, uint32_t addr_hi, void *rec);
uint8_t  mp_ble_adv_encrypt_hook(void *cb, const uint8_t *orig_key_le, const uint8_t *pt_le, uint32_t arg3);

/* Exposed for host unit testing */
void mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);
void mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct);
int  mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt);
void mp_kdf1_ratchet(uint8_t key[16], uint32_t steps);
void mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]);
void mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]);
void mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]);

#endif /* AB1561M_TARGETS_H */
