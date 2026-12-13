#ifndef TARGETS_1562AE_H
#define TARGETS_1562AE_H

#include <stdint.h>
#include <stddef.h>

/* ============================================================================
 * Verified Airoha AB1562AE Dual-Bud Flash, Mask ROM & DRAM Symbols
 * Targets:
 *   - TARGET_H25_L : AirPods Max V3 TB Metal Left  (V310.6.25.13, VMA 0x28158000)
 *   - TARGET_H25_R : AirPods Max V3 TB Metal Right (V310.6.25.13, VMA 0x28165000)
 *   - TARGET_S505  : AirPods Pro 2 V5.2 TB L+R     (V310.6.505.190, VMA 0x28167000)
 *   - MP_HOST_TEST : Native host unit test harness
 * ============================================================================ */

#define NVKEY_MAGIC_PAIRING         0xFC20u /* Verified 0 refs in H25 L/R & S505 L/R */
#define MP_CID                      0x0030u /* Apple MagicPairing L2CAP Fixed Channel */
#define MP_CID_SIGNALLING           0x0001u /* BR/EDR L2CAP Signaling Channel */
#define MP_MSG_MORE_DATA            0x0601u /* Airoha Stream MESSAGE_MORE_DATA */
#define MP_AWS_IF_OPCODE_APP        133u    /* 0x85: AWS-MCE IF App Sync Packet */
#define MP_AWS_SUB_OP               0x5Au   /* Unused sub-opcode (> 23) for MP key sync */

#ifndef MP_HOST_TEST

/* Shared AB1562AE Mask ROM entry points (identical across H25 L/R & S505 L/R) */
#define ADDR_ROM_L2CAP_GET_SRC_HDLR 0x0430B9A4u /* (uint16_t cid, uint32_t *out_id) -> void* */
#define ADDR_ROM_L2CAP_GET_SNK_HDLR 0x0430BA80u /* (uint16_t cid, uint32_t *out_id) -> void* */
#define ADDR_ROM_L2CAP_GET_RX_LOCK  0x0430BD30u /* (uint16_t cid) -> uint16_t* */
#define ADDR_ROM_L2CAP_GET_REM_CID  0x0430BE64u /* (uint16_t cid) -> uint16_t */
#define ADDR_ROM_L2CAP_GET_MTU      0x0430BF74u /* (uint16_t cid) -> uint16_t */
#define ADDR_ROM_BLE_SET_ADV_ENABLE 0x04309EF8u /* (void *handler, uint8_t enable) */
#define ADDR_FW_MALLOC              0x0459577Cu /* (uint32_t size) -> void* (IRAM) */

#if defined(TARGET_H25_L)

#define MP_STATE_PTR_ADDR           0x04506B3Cu /* Boot-zeroed 4B ptr (.bss start 0x04506B40 -> 0x04506B3C) */
#define LOCAL_BDADDR_RAM_ADDR       0x04503E20u /* 6-byte LSB-first BR/EDR local BD_ADDR */
#define BLE_ADV_HANDLER_ADDR        0x2811B0A8u /* Stock BLE ADV Handler */
#define L2CAP_DYN_SRC_TBL_ADDR      0x045037DCu /* cid 79..81 table (+cid*44 +0x1FC/+0x208) */
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504750u /* 3-entry * 44B sink table & rx_lock base (-0xD7A) */
#define L2CAP_DYN_REMCID_TBL_ADDR   0x045038C4u /* cid 79..81 remote CID (+cid*44 +254) */
#define L2CAP_DYN_MTU_TBL_ADDR      0x045038C8u /* cid 79..81 MTU (+cid*44 +254) */

#define ADDR_HW_TRNG_BYTES          0x280E221Cu
#define ADDR_NVKEY_READ_FULL        0x280EBE34u
#define ADDR_NVKEY_WRITE_FULL       0x280EBC9Cu
#define ADDR_NEWTON_SEND_AACP       0x2802DB20u
#define ADDR_SINK_CLAIM             0x280BD7B4u
#define ADDR_SINK_MAP               0x28111C70u
#define ADDR_SINK_FLUSH             0x28111C88u
#define ADDR_SOURCE_SIZE            0x28111BD8u
#define ADDR_SOURCE_MAP             0x28111BF0u
#define ADDR_SOURCE_DROP            0x28111C08u
#define ADDR_STREAM_SINK_FROM_SRC   0x280BDCFCu
#define ADDR_ACL_IDX_FROM_HANDLE    0x2808DC4Cu
#define ADDR_REMOTE_BDADDR_BY_IDX   0x2808DD68u
#define ADDR_HCI_SEND_CMD           0x28098890u
#define ADDR_ORIG_LINKKEY_LOOKUP    0x28093518u
#define ADDR_AWS_MCE_SEND_IF        0x280D05E8u
#define HAS_BLE_ADV_ENCRYPT         0

#elif defined(TARGET_H25_R)

#define MP_STATE_PTR_ADDR           0x0450703Cu /* Boot-zeroed 4B ptr (.bss start 0x04507040 -> 0x0450703C) */
#define LOCAL_BDADDR_RAM_ADDR       0x04504250u
#define BLE_ADV_HANDLER_ADDR        0x281271D8u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503C0Cu
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504B80u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503CF4u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503CF8u

#define ADDR_HW_TRNG_BYTES          0x280EAAFCu
#define ADDR_NVKEY_READ_FULL        0x280F477Cu
#define ADDR_NVKEY_WRITE_FULL       0x280F45E4u
#define ADDR_NEWTON_SEND_AACP       0x28030EE4u
#define ADDR_SINK_CLAIM             0x280C5994u
#define ADDR_SINK_MAP               0x2811D6F8u
#define ADDR_SINK_FLUSH             0x2811D710u
#define ADDR_SOURCE_SIZE            0x2811D660u
#define ADDR_SOURCE_MAP             0x2811D678u
#define ADDR_SOURCE_DROP            0x2811D690u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C5EDCu
#define ADDR_ACL_IDX_FROM_HANDLE    0x28095D6Cu
#define ADDR_REMOTE_BDADDR_BY_IDX   0x28095E88u
#define ADDR_HCI_SEND_CMD           0x280A09A8u
#define ADDR_BLE_ENCRYPT_REQ        0x280A97FCu
#define ADDR_ORIG_LINKKEY_LOOKUP    0x2809B638u
#define ADDR_AWS_MCE_SEND_IF        0x280D87D0u
#define HAS_BLE_ADV_ENCRYPT         1

#elif defined(TARGET_S505)

#define MP_STATE_PTR_ADDR           0x0450707Cu /* Boot-zeroed 4B ptr (.bss start 0x04507080 -> 0x0450707C) */
#define LOCAL_BDADDR_RAM_ADDR       0x04504240u
#define BLE_ADV_HANDLER_ADDR        0x281296C8u
#define L2CAP_DYN_SRC_TBL_ADDR      0x04503BFCu
#define L2CAP_DYN_SINK_TBL_ADDR     0x04504B70u
#define L2CAP_DYN_REMCID_TBL_ADDR   0x04503CE4u
#define L2CAP_DYN_MTU_TBL_ADDR      0x04503CE8u

#define ADDR_HW_TRNG_BYTES          0x280ED784u
#define ADDR_NVKEY_READ_FULL        0x280F7474u
#define ADDR_NVKEY_WRITE_FULL       0x280F72DCu
#define ADDR_NEWTON_SEND_AACP       0x2803433Cu
#define ADDR_SINK_CLAIM             0x280C858Cu
#define ADDR_SINK_MAP               0x2811FBD8u
#define ADDR_SINK_FLUSH             0x2811FBF0u
#define ADDR_SOURCE_SIZE            0x2811FB40u
#define ADDR_SOURCE_MAP             0x2811FB58u
#define ADDR_SOURCE_DROP            0x2811FB70u
#define ADDR_STREAM_SINK_FROM_SRC   0x280C8AD4u
#define ADDR_ACL_IDX_FROM_HANDLE    0x28098934u
#define ADDR_REMOTE_BDADDR_BY_IDX   0x28098A50u
#define ADDR_HCI_SEND_CMD           0x280A3570u
#define ADDR_BLE_ENCRYPT_REQ        0x280AC3C4u
#define ADDR_ORIG_LINKKEY_LOOKUP    0x2809E200u
#define ADDR_AWS_MCE_SEND_IF        0x280DB5ECu
#define HAS_BLE_ADV_ENCRYPT         1

#else
#error "Define one of TARGET_H25_L, TARGET_H25_R, TARGET_S505, or MP_HOST_TEST"
#endif

#define FN_XT(ret, addr, ...) ((ret (*)(__VA_ARGS__))((uintptr_t)(addr)))

#define fw_trng_bytes           FN_XT(void,            ADDR_HW_TRNG_BYTES,          uint8_t *, uint32_t)
#define fw_nvkey_read           FN_XT(uint16_t,        ADDR_NVKEY_READ_FULL,        uint16_t, void *, uint16_t)
#define fw_nvkey_write          FN_XT(uint16_t,        ADDR_NVKEY_WRITE_FULL,       uint16_t, const void *, uint16_t)
#define fw_malloc               FN_XT(void *,          ADDR_FW_MALLOC,              uint32_t)
#define fw_newton_send_aacp     FN_XT(void,            ADDR_NEWTON_SEND_AACP,       void *, uint16_t, const uint8_t *)
#define fw_sink_claim           FN_XT(uint32_t,        ADDR_SINK_CLAIM,             void *, uint32_t)
#define fw_sink_map             FN_XT(uint8_t *,       ADDR_SINK_MAP,               void *)
#define fw_sink_flush           FN_XT(int32_t,         ADDR_SINK_FLUSH,             void *, uint32_t)
#define fw_source_size          FN_XT(uint16_t,        ADDR_SOURCE_SIZE,            void *)
#define fw_source_map           FN_XT(const uint8_t *, ADDR_SOURCE_MAP,             void *)
#define fw_source_drop          FN_XT(void,            ADDR_SOURCE_DROP,            void *, uint16_t)
#define fw_sink_from_src        FN_XT(void *,          ADDR_STREAM_SINK_FROM_SRC,   void *)
#define fw_acl_idx              FN_XT(uint8_t,         ADDR_ACL_IDX_FROM_HANDLE,    uint16_t)
#define fw_remote_bdaddr        FN_XT(const uint8_t *, ADDR_REMOTE_BDADDR_BY_IDX,   uint8_t)
#define fw_hci_send_cmd         FN_XT(void,            ADDR_HCI_SEND_CMD,           uint8_t, uint16_t, uint8_t, const void *)
#define fw_ble_set_adv_en       FN_XT(void,            ADDR_ROM_BLE_SET_ADV_ENABLE, void *, uint8_t)
#define fw_orig_lk_lookup       FN_XT(uint16_t,        ADDR_ORIG_LINKKEY_LOOKUP,    uint32_t, uint32_t, void *)
#define fw_aws_send_if          FN_XT(uint32_t,        ADDR_AWS_MCE_SEND_IF,        uint8_t, uint16_t, const void *)
#define fw_rom_l2cap_src_hdlr   FN_XT(void *,          ADDR_ROM_L2CAP_GET_SRC_HDLR, uint16_t, uint32_t *)
#define fw_rom_l2cap_snk_hdlr   FN_XT(void *,          ADDR_ROM_L2CAP_GET_SNK_HDLR, uint16_t, uint32_t *)
#define fw_rom_l2cap_rem_cid    FN_XT(uint16_t,        ADDR_ROM_L2CAP_GET_REM_CID,  uint16_t)
#define fw_rom_l2cap_mtu        FN_XT(uint16_t,        ADDR_ROM_L2CAP_GET_MTU,      uint16_t)
#define fw_rom_l2cap_rx_lock    FN_XT(uint16_t *,      ADDR_ROM_L2CAP_GET_RX_LOCK,  uint16_t)

#if HAS_BLE_ADV_ENCRYPT
#define fw_ble_encrypt_req      FN_XT(uint8_t,         ADDR_BLE_ENCRYPT_REQ,        void *, const uint8_t *, const uint8_t *, uint32_t)
#endif

static inline const uint8_t *fw_local_bdaddr(void) {
    return (const uint8_t *)(uintptr_t)LOCAL_BDADDR_RAM_ADDR;
}
static inline uint16_t fw_source_acl_handle(const void *src) {
    return *(const uint16_t *)((const uint8_t *)src + 54u);
}

#else /* MP_HOST_TEST */

#define HAS_BLE_ADV_ENCRYPT     1
#define BLE_ADV_HANDLER_ADDR    0x281271D8u

void           host_trng_bytes(uint8_t *dst, uint32_t len);
uint16_t       host_nvkey_read(uint16_t id, void *buf, uint16_t len);
uint16_t       host_nvkey_write(uint16_t id, const void *buf, uint16_t len);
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
uint32_t       host_aws_send_if(uint8_t opcode, uint16_t len, const void *buf);
void          *host_rom_l2cap_src_hdlr(uint16_t cid, uint32_t *out_id);
void          *host_rom_l2cap_snk_hdlr(uint16_t cid, uint32_t *out_id);
uint16_t       host_rom_l2cap_rem_cid(uint16_t cid);
uint16_t       host_rom_l2cap_mtu(uint16_t cid);
uint16_t      *host_rom_l2cap_rx_lock(uint16_t cid);
const uint8_t *host_local_bdaddr(void);
uint16_t       host_source_acl_handle(const void *src);
void         **host_state_ptr_slot(void);

#define fw_trng_bytes           host_trng_bytes
#define fw_nvkey_read           host_nvkey_read
#define fw_nvkey_write          host_nvkey_write
#define fw_malloc               host_malloc
#define fw_newton_send_aacp     host_newton_send_aacp
#define fw_sink_claim           host_sink_claim
#define fw_sink_map             host_sink_map
#define fw_sink_flush           host_sink_flush
#define fw_source_size          host_source_size
#define fw_source_map           host_source_map
#define fw_source_drop          host_source_drop
#define fw_sink_from_src        host_sink_from_src
#define fw_acl_idx              host_acl_idx
#define fw_remote_bdaddr        host_remote_bdaddr
#define fw_hci_send_cmd         host_hci_send_cmd
#define fw_ble_set_adv_en       host_ble_set_adv_en
#define fw_ble_encrypt_req      host_ble_encrypt_req
#define fw_orig_lk_lookup       host_orig_lk_lookup
#define fw_aws_send_if          host_aws_send_if
#define fw_rom_l2cap_src_hdlr   host_rom_l2cap_src_hdlr
#define fw_rom_l2cap_snk_hdlr   host_rom_l2cap_snk_hdlr
#define fw_rom_l2cap_rem_cid    host_rom_l2cap_rem_cid
#define fw_rom_l2cap_mtu        host_rom_l2cap_mtu
#define fw_rom_l2cap_rx_lock    host_rom_l2cap_rx_lock
#define fw_local_bdaddr         host_local_bdaddr
#define fw_source_acl_handle    host_source_acl_handle

#endif /* MP_HOST_TEST */

/* Exported crypto & hook entry points */
void      mp_aes128_ecb(const uint8_t key[16], const uint8_t in[16], uint8_t out[16]);
void      mp_aes_siv_encrypt(const uint8_t siv_key[32], const uint8_t *pt, size_t pt_len, uint8_t *out_siv_ct);
int       mp_aes_siv_decrypt(const uint8_t siv_key[32], const uint8_t *siv_ct, size_t siv_ct_len, uint8_t *out_pt);
void      mp_kdf1_ratchet(uint8_t key[16], uint32_t steps);
void      mp_kdf2_siv_key(const uint8_t acc_key[16], uint8_t siv_key[32]);
void      mp_kdf3_link_key(const uint8_t local_rand2[16], const uint8_t remote_rand[16], uint8_t link_key[16]);
void      mp_derive_ble_rpa(const uint8_t irk_le[16], const uint8_t rand3[3], uint8_t rpa_le[6]);

void     *mp_l2cap_get_src_handler(uint16_t cid, uint32_t *out_id);
void     *mp_l2cap_get_sink_handler(uint16_t cid, uint32_t *out_id);
uint16_t  mp_l2cap_get_remote_cid(uint16_t cid);
uint16_t  mp_l2cap_get_channel_mtu(uint16_t cid);
uint16_t *mp_l2cap_get_rx_lock(uint16_t cid);
uint32_t  mp_cid1_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext);
uint32_t  mp_cid30_handler(void *task, uint16_t msg_id, void *msg, uint32_t id_ext);
void      mp_aacp_send_0031_hook(void *conn_ctx, uint16_t orig_len, const uint8_t *orig_buf);
uint32_t  mp_aacp_rx_hook(void *conn_ctx, const uint8_t *pkt, uint16_t len);
uint16_t  mp_link_key_lookup_hook(uint32_t addr_lo, uint32_t addr_hi, void *rec);
uint32_t  mp_aws_rx_hook(const uint8_t *pkt, uint16_t len);
#if HAS_BLE_ADV_ENCRYPT
uint8_t   mp_ble_adv_encrypt_hook(void *cb, const uint8_t *orig_key_le, const uint8_t *pt_le, uint32_t arg3);
#endif
void      mp_init_hook(void);

#endif /* TARGETS_1562AE_H */
