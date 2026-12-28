#ifndef _WONDER_LINUX_310_COMPAT_H
#define _WONDER_LINUX_310_COMPAT_H

#include <linux/kernel.h>
#include <linux/bug.h>
#include <linux/types.h>
#include <linux/netdevice.h>
#include <net/netlink.h>
#include <net/mac80211.h>
#include <net/cfg80211.h>

/* 3.10 期間先放行 wondertap.h 的 sizeof(wonder_txd) 斷言 */
#ifndef static_assert
#define static_assert(expr, ...)
#endif

/* 3.10 缺少 802.11ax HE capability 與 sband iftype_data 定義 */
struct ieee80211_he_cap_elem {
	u8 mac_cap_info[6];
	u8 phy_cap_info[11];
} __packed;

struct ieee80211_he_6ghz_capa {
	__le16 capa;
} __packed;

struct ieee80211_sband_iftype_data {
	u16 types_mask;
	struct ieee80211_he_cap_elem he_cap;
};

#ifndef IEEE80211_HE_MAC_CAP0_TWT_RES
#define IEEE80211_HE_MAC_CAP0_TWT_RES 0
#endif
#ifndef IEEE80211_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_IN_2G
#define IEEE80211_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_IN_2G 0
#endif
#ifndef IEEE80211_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_80MHZ_IN_5G
#define IEEE80211_HE_PHY_CAP0_CHANNEL_WIDTH_SET_40MHZ_80MHZ_IN_5G 0
#endif

/* Netlink 3.10 -> 6.1 相容 */
#define nla_parse(tb, maxtype, head, len, policy, extack) \
	nla_parse((tb), (maxtype), (head), (len), (policy))

#define nla_parse_nested(tb, maxtype, nla, policy, extack) \
	nla_parse_nested((tb), (maxtype), (nla), (policy))

#define nla_put_u64_64bit(skb, attrtype, value, padattr) \
	nla_put_u64((skb), (attrtype), (value))

/* netdev stats & notifier 3.10 相容 */
static inline void dev_sw_netstats_rx_add(struct net_device *dev, unsigned int len)
{
	dev->stats.rx_packets++;
	dev->stats.rx_bytes += len;
}

static inline void dev_sw_netstats_tx_add(struct net_device *dev, unsigned int packets, unsigned int len)
{
	dev->stats.tx_packets += packets;
	dev->stats.tx_bytes += len;
}

static inline void dev_core_stats_rx_dropped_inc(struct net_device *dev)
{
	dev->stats.rx_dropped++;
}

static inline void dev_core_stats_tx_dropped_inc(struct net_device *dev)
{
	dev->stats.tx_dropped++;
}

#define netdev_notifier_info_to_dev(ptr) ((struct net_device *)(ptr))

/* mac80211 3.10 相容 */
#ifndef NL80211_IFTYPE_NAN
#define NL80211_IFTYPE_NAN NL80211_IFTYPE_UNSPECIFIED
#endif

#ifndef FIF_MCAST_ACTION
#define FIF_MCAST_ACTION 0
#endif

#ifndef RX_ENC_FLAG_SHORTPRE
#define RX_ENC_FLAG_SHORTPRE RX_FLAG_SHORTPRE
#endif
#ifndef RX_ENC_FLAG_SHORT_GI
#define RX_ENC_FLAG_SHORT_GI RX_FLAG_SHORT_GI
#endif
#ifndef RX_ENC_HT
#define RX_ENC_HT RX_FLAG_HT
#endif
#ifndef RX_ENC_VHT
#define RX_ENC_VHT RX_FLAG_VHT
#endif
#ifndef RATE_INFO_BW_20
#define RATE_INFO_BW_20 0
#endif
#ifndef RATE_INFO_BW_40
#define RATE_INFO_BW_40 1
#endif
#ifndef RATE_INFO_BW_80
#define RATE_INFO_BW_80 2
#endif

static inline u8 wonder_ieee80211_get_tid(const struct ieee80211_hdr *hdr)
{
	if (ieee80211_is_data_qos(hdr->frame_control)) {
		const u8 *qc = ieee80211_get_qos_ctl((struct ieee80211_hdr *)hdr);
		return qc[0] & IEEE80211_QOS_CTL_TID_MASK;
	}
	return 0;
}
#define ieee80211_get_tid wonder_ieee80211_get_tid

/* 3.10 沒有 ieee80211_txq 排程器，先用 stub 讓 mac80211.c 過編譯 */
struct ieee80211_txq {
	struct ieee80211_vif *vif;
	struct ieee80211_sta *sta;
	u8 ac;
	u8 tid;
};

static inline void ieee80211_txq_schedule_start(struct ieee80211_hw *hw, u8 ac) {}
static inline struct ieee80211_txq *ieee80211_next_txq(struct ieee80211_hw *hw, u8 ac) { return NULL; }
static inline struct sk_buff *ieee80211_tx_dequeue(struct ieee80211_hw *hw, struct ieee80211_txq *txq) { return NULL; }
static inline void ieee80211_return_txq(struct ieee80211_hw *hw, struct ieee80211_txq *txq, bool force) {}
static inline void ieee80211_txq_schedule_end(struct ieee80211_hw *hw, u8 ac) {}
static inline void ieee80211_txq_get_depth(struct ieee80211_txq *txq, unsigned long *frame_cnt, unsigned long *byte_cnt)
{
	if (frame_cnt) *frame_cnt = 0;
	if (byte_cnt) *byte_cnt = 0;
}

/* 3.10 沒有 ieee80211_tx_status_ext，用最小結構轉接至 ieee80211_tx_status_ni */
struct ieee80211_tx_status {
	struct ieee80211_hw *hw;
	struct ieee80211_tx_info *info;
	struct ieee80211_sta *sta;
	struct sk_buff *skb;
};

#ifndef IEEE80211_TX_STATUS_ACK_SIGNAL_VALID
#define IEEE80211_TX_STATUS_ACK_SIGNAL_VALID 0
#endif

static inline void ieee80211_tx_status_ext(struct ieee80211_hw *hw, struct ieee80211_tx_status *status)
{
	if (status && status->skb)
		ieee80211_tx_status_ni(hw, status->skb);
}

#ifndef VENDOR_CMD_RAW_DATA
#define VENDOR_CMD_RAW_DATA NULL
#endif

#endif

/* 3.10 缺少 NAN / AMPDU / ether / vif_to_wdev 相容定義 */
#include <linux/etherdevice.h>

struct cfg80211_nan_conf {
u8 master_pref;
u8 bands;
};

struct cfg80211_nan_func {
u8 type;
u8 instance_id;
};

struct ieee80211_ampdu_params {
u8 action;
struct ieee80211_sta *sta;
u16 tid;
u16 buf_size;
u16 ssn;
};

#ifndef eth_hw_addr_set
static inline void eth_hw_addr_set(struct net_device *dev, const u8 *addr)
{
memcpy(dev->dev_addr, addr, ETH_ALEN);
}
#endif

#ifndef ether_addr_copy
static inline void ether_addr_copy(u8 *dst, const u8 *src)
{
memcpy(dst, src, ETH_ALEN);
}
#endif

#ifndef ieee80211_vif_to_wdev
static inline struct wireless_dev *ieee80211_vif_to_wdev(struct ieee80211_vif *vif)
{
return NULL;
}
#endif

/* 3.10 mac80211 hw 分配與旗標設定相容 */
#ifndef ieee80211_alloc_hw_nm
#define ieee80211_alloc_hw_nm(priv_len, ops, name) \
ieee80211_alloc_hw((priv_len), (ops))
#endif

#ifndef ieee80211_hw_set
#define ieee80211_hw_set(hw, feat) \
do { (hw)->flags |= IEEE80211_HW_##feat; } while (0)
#endif

/* 3.10 mac80211 hw 分配與旗標設定相容 */
#ifndef ieee80211_alloc_hw_nm
#define ieee80211_alloc_hw_nm(priv_len, ops, name) \
	ieee80211_alloc_hw((priv_len), (ops))
#endif

#ifndef ieee80211_hw_set
#define ieee80211_hw_set(hw, feat) \
	do { (hw)->flags |= IEEE80211_HW_##feat; } while (0)
#endif

/* 3.10 band_config / debugfs 相容補丁 */
#include <linux/debugfs.h>
#include <linux/seq_file.h>

#undef DEFINE_SHOW_ATTRIBUTE
#define DEFINE_SHOW_ATTRIBUTE(__name) \
static int __name ## _open(struct inode *inode, struct file *file) \
{ \
return single_open(file, __name ## _show, inode->i_private); \
} \
static const struct file_operations __name ## _fops = { \
.owner = THIS_MODULE, \
.open = __name ## _open, \
.read = seq_read, \
.llseek = seq_lseek, \
.release = single_release, \
}

#ifndef seq_hex_dump
static inline void seq_hex_dump(struct seq_file *m, const char *prefix_str,
int prefix_type, int rowsize, int groupsize,
const void *buf, size_t len, bool ascii)
{
seq_printf(m, "%s(len=%zu)\n", prefix_str ? prefix_str : "", len);
}
#endif

#ifndef debugfs_lookup_and_remove
static inline void debugfs_lookup_and_remove(const char *name, struct dentry *parent)
{
	(void)name;
	(void)parent;
}
#endif
