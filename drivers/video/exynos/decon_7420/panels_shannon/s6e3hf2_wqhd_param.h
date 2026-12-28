#ifndef __S6E3HF2_WQHD_PARAM_H__
#define __S6E3HF2_WQHD_PARAM_H__

#include <linux/types.h>
#include <linux/kernel.h>


/* lcd_seq_info already defined */

#define S6E3HF2_POWER_IS_ON(pwr)			(pwr <= FB_BLANK_NORMAL)
#define S6E3HF2_LEVEL_IS_HBM(brightness)	(brightness == S6E3HF2_EXTEND_BRIGHTNESS)
#define S6E3HF2_UNDER_MINUS_20(temperature)	(temperature <= -20)
#define S6E3HF2_UNDER_0(temperature)	(temperature <= 0)


#define S6E3HF2_CAPS_IS_ON(nit)				(nit >= 41)

#define S6E3HF2_NORMAL_TEMPERATURE			25	/* 25 degrees Celsius */
#define S6E3HF2_EXTEND_BRIGHTNESS 	439
#define S6E3HF2_UI_MAX_BRIGHTNESS 	255
#define S6E3HF2_UI_MIN_BRIGHTNESS 	0
#define S6E3HF2_UI_DEFAULT_BRIGHTNESS 134

#define S6E3HF2_MTP_ADDR 			0xC8
#define S6E3HF2_MTP_SIZE 			35
#define S6E3HF2_MTP_DATE_SIZE 		S6E3HF2_MTP_SIZE + 9
#define S6E3HF2_COORDINATE_REG		0xA1
#define S6E3HF2_COORDINATE_LEN		4
#define S6E3HF2_HBMGAMMA_REG		0xB4
#define S6E3HF2_HBMGAMMA_LEN		31



#define S6E3HF2_ID_REG				0x04
#define S6E3HF2_ID_LEN				3
#define S6E3HF2_CODE_REG			0xD6
#define S6E3HF2_CODE_LEN			5
#define S6E3HF2_TSET_REG			0xB8 /* TSET: Global para 8th */
#define S6E3HF2_TSET_LEN			9
#define S6E3HF2_TSET_MINUS_OFFSET			0x03
#define S6E3HF2_ELVSS_REG			0xB6
#define S6E3HF2_ELVSS_LEN			23   /* elvss: Global para 22th */
#define S6E3HF2_VINT_REG					0xF4
#define S6E3HF2_VINT_LEN					3

#define S6E3HF2_GAMMA_CMD_CNT 		36
#define S6E3HF2_AID_CMD_CNT			3
#define S6E3HF2_ELVSS_CMD_CNT		3


#define S6E3HF2_WQXGA_ID1 		0x404013
#define S6E3HF2_WQXGA_ID2 		0x404014


#define S6E3HF2_HBM_ELVSS_INDEX		21
#define S6E3HF2_A2_LINE_ID		0x40
#define S6E3HF2_A3_LINE_ID		0x80
#define S6E3HF2_RDDPM_ADDR		0x0A
#define S6E3HF2_RDDSM_ADDR		0x0E
#define S6E3HF2_LCDTYPE_WQHD	0
#define S6E3HF2_LCDTYPE_WQXGA	1

#define S6E3HF2_MAX_BRIGHTNESS	360
#define S6E3HF2_HBM_BRIGHTNESS	600


#define S6E3HF2_REG_DSI_ADDR 	0xF2
#define S6E3HF2_REG_DSI_LEN 	1
#define S6E3HF2_REG_MIC_ADDR 	0xF9
#define S6E3HF2_REG_MIC_LEN	1

#ifdef CONFIG_LCD_DOZE_MODE
#define	S6E3HF2_ALPM_OFF			0
#define S6E3HF2_ALPM_ON_LOW			1
#define S6E3HF2_HLPM_ON_LOW			2
#define S6E3HF2_ALPM_ON_HIGH			3
#define S6E3HF2_HLPM_ON_HIGH			4
#endif

#if defined(CONFIG_LCD_ALPM) || defined(CONFIG_LCD_DOZE_MODE)
#define S6E3HF2_UNSUPPORT_ALPM					0
#define S6E3HF2_SUPPORT_30HZALPM				1
#define S6E3HF2_SUPPORT_LOWHZALPM				2
#endif

static const unsigned int S6E3HF2_VINT_DIM_TABLE[] = {
	5,	6,	7,	8,	9,
	10,	11,	12,	13,	14
};

static const unsigned char S6E3HF2_VINT_TABLE[] = {
	0x18, 0x19, 0x1A, 0x1B, 0x1C,
	0x1D, 0x1E, 0x1F, 0x20, 0x21
};

static const unsigned char S6E3HF2_SEQ_TEST_KEY_ON_F0[] = {
	0xF0,
	0x5A, 0x5A
};

static const unsigned char S6E3HF2_SEQ_TEST_KEY_OFF_F0[] = {
	0xF0,
	0xA5, 0xA5
};

static const unsigned char SEQ_TEST_KEY_ON_F1[] = {
	0xF1,
	0x5A, 0x5A,
};

static const unsigned char SEQ_TEST_KEY_OFF_F1[] = {
	0xF1,
	0xA5, 0xA5,
};

static const unsigned char S6E3HF2_SEQ_TEST_KEY_ON_FC[] = {
	0xFC,
	0x5A, 0x5A
};

static const unsigned char S6E3HF2_SEQ_TEST_KEY_OFF_FC[] = {
	0xFC,
	0xA5, 0xA5
};

static const unsigned char SEQ_SLEEP_OUT[] = {
	0x11
};

static const unsigned char SEQ_SLEEP_IN[] = {
	0x10
};

static const unsigned char SEQ_DISPLAY_ON[] = {
	0x29
};

static const unsigned char SEQ_DISPLAY_OFF[] = {
	0x28
};

static const unsigned char SEQ_SINGLE_DSI_1[] = {
	0xF2,
	0x67
};

static const unsigned char SEQ_SINGLE_DSI_2[] = {
	0xF9,
	0x29
};

static const unsigned char SEQ_GAMMA_CONDITION_SET[] = {
	0xCA,
	0x01, 0x00, 0x01, 0x00, 0x01, 0x00,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x80, 0x80, 0x80,
	0x00, 0x00, 0x00,
	0x00, 0x00
};

static const unsigned char SEQ_AOR_CONTROL[] = {
	0xB2,
	0x03, 0x10
};

static const unsigned char SEQ_ELVSS_SET[] = {
	0xB6,
	0x9C,	/* MPS_CON: ACL OFF */
	0x0A	/* ELVSS: MAX*/
};

static const unsigned char S6E3HF2_SEQ_GAMMA_UPDATE[] = {
	0xF7,
	0x03
};

static const unsigned char S6E3HF2_SEQ_GAMMA_UPDATE_L[] = {
	0xF7,
	0x00,
};

static const unsigned char SEQ_TSET_GLOBAL[] = {
	0xB0,
	0x07
};

static const unsigned char SEQ_TSET[] = {
	0xB8,
	0x19
};

static const unsigned char S6E3HF2_SEQ_TE_ON[] = {
	0x35
};
static const unsigned char S6E3HF2_SEQ_TE_OFF[] = {
	0x34,
};

static const unsigned char SEQ_TSP_TE[] = {
	0xBD,
	0x11, 0x11, 0x02, 0x16, 0x02, 0x16
};

static const unsigned char SEQ_PENTILE_SETTING[] = {
	0xC0,
	0x00, 0x00, 0xD8, 0xD8
};

static const unsigned char SEQ_POC_SETTING1[] = {
	0xB0,
	0x20
};

static const unsigned char SEQ_POC_SETTING2[] = {
	0xFE,
	0x04
};

static const unsigned char SEQ_PCD_SETTING[] = {
	0xCC,
	0x40, 0x51
};

static const unsigned char SEQ_ERR_FG_SETTING[] = {
	0xED,
	0x44
};

static const unsigned char SEQ_TE_START_SETTING[] = {
	0xB9,
	0x10, 0x09, 0xFF, 0x00, 0x09
};

static const unsigned char S6E3HF2_SEQ_HBM_OFF[] = {
	0x53,
	0x00
};

static const unsigned char SEQ_HBM_ON[] = {
	0x53,
	0xC0
};

static const unsigned char S6E3HF2_SEQ_ACL_OFF[] = {
	0x55,
	0x00
};
static const unsigned char S6E3HF2_SEQ_ACL_ON[] = {
	0x55,
	0x02,
};

// parameter : 2nd : start 60% = 0x99, start 50% = 0x7F
// parameter : 4nd : ACL 5%=0x06, 8%=0x09, 12%=0x0E, 15%=0x12
static const unsigned char S6E3HF2_SEQ_ACL_OFF_OPR[] = {
	0xB5,
	0x40, 0x7F, 0x27, 0x0E
};

static const unsigned char S6E3HF2_SEQ_ACL_ON_OPR_5[] = {
	0xB5,
	0x50, 0x7F, 0x27, 0x06
};

static const unsigned char S6E3HF2_SEQ_ACL_ON_OPR_8[] = {
	0xB5,
	0x50, 0x7F, 0x27, 0x09
};

static const unsigned char S6E3HF2_SEQ_ACL_ON_OPR_12[] = {
	0xB5,
	0x50, 0x7F, 0x27, 0x0E
};

static const unsigned char S6E3HF2_SEQ_ACL_ON_OPR_15[] = {
	0xB5,
	0x50, 0x7F, 0x27, 0x12
};

static const unsigned char SEQ_WQXGA_PARTIAL_UPDATE[] = {
	0x2A,
	0x00, 0x00, 0x05, 0x9F,
};

#define S6E3HF2_ACL_OPR_LEN		ARRAY_SIZE(S6E3HF2_SEQ_ACL_ON_OPR_12)
#define S6E3HF2_ACL_CMD_LEN		ARRAY_SIZE(S6E3HF2_SEQ_ACL_ON)

enum {
	S6E3HF2_HBM_STATUS_OFF,
	S6E3HF2_HBM_STATUS_ON,
	S6E3HF2_HBM_STATUS_MAX,
};

enum {
	S6E3HF2_ACL_STATUS_OFF,
	S6E3HF2_ACL_STATUS_ON,
	S6E3HF2_ACL_STATUS_MAX
};

enum {
	S6E3HF2_ACL_OPR_OFF,
	S6E3HF2_ACL_OPR_8P,
	S6E3HF2_ACL_OPR_15P,
	S6E3HF2_ACL_OPR_MAX
};

#if defined(CONFIG_FB_DSU)
static const unsigned char S6E3HF2_SEQ_DDI_SCALER_WQHD_00[] = {
	0xBA,
	0x01
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_FHD_00[] = {
	0xBA,
	0x00
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_FHD_01[] = {
	0x2A,
	0x00, 0x00, 0x04, 0x37,
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_FHD_02[] = {
	0x2B,
	0x00, 0x00, 0x07, 0x7F,
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_HD_00[] = {
	0xBA,
	0x01
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_HD_01[] = { /* HA2 not support HD */
	0x2A,
	0x00, 0x00, 0x02, 0xCF,
};

static const unsigned char S6E3HF2_SEQ_DDI_SCALER_HD_02[] = {
	0x2B,
	0x00, 0x00, 0x04, 0xFF,
};
#endif

#if defined(CONFIG_SEC_FACTORY) && defined(CONFIG_EXYNOS_DECON_LCD_MCD)

static const unsigned char SEQ_MCD_ON_SET1[][2] = {
	{0xF4, 0x84},
	{0xB0, 0x04}, {0xCB, 0xB4}, {0xB0, 0x08}, {0xCB, 0xE3},
	{0xB0, 0x09}, {0xCB, 0x02}, {0xB0, 0x11}, {0xCB, 0x00},
	{0xB0, 0x12}, {0xCB, 0x1A}, {0xB0, 0x13}, {0xCB, 0xC0},
	{0xB0, 0x14}, {0xCB, 0x1A}, {0xB0, 0x1F}, {0xCB, 0x03},
	{0xB0, 0x20}, {0xCB, 0x22}, {0xB0, 0x21}, {0xCB, 0x3D},
	{0xB0, 0x22}, {0xCB, 0xA2}, {0xB0, 0x23}, {0xCB, 0xD2},
	{0xB0, 0x27}, {0xCB, 0x44}, {0xB0, 0x28}, {0xCB, 0x45},
	{0xB0, 0x33}, {0xCB, 0xD2}, {0xB0, 0x37}, {0xCB, 0x04},
	{0xB0, 0x38}, {0xCB, 0x05}, {0xB0, 0x45}, {0xCB, 0x00},
	{0xB0, 0x05}, {0xF6, 0x3A}
};

static const unsigned char SEQ_MCD_ON_SET2[][2] = {
	{0xB0, 0x03}, {0xBB, 0x30}
};

static const unsigned char SEQ_MCD_OFF_SET1[][2] = {
	{0xB0, 0x04}, {0xCB, 0xF4}, {0xB0, 0x08}, {0xCB, 0xE1},
	{0xB0, 0x09}, {0xCB, 0x06}, {0xB0, 0x11}, {0xCB, 0x15},
	{0xB0, 0x12}, {0xCB, 0x99}, {0xB0, 0x13}, {0xCB, 0x00},
	{0xB0, 0x14}, {0xCB, 0x00}, {0xB0, 0x1F}, {0xCB, 0x12},
	{0xB0, 0x20}, {0xCB, 0xCE}, {0xB0, 0x21}, {0xCB, 0x00},
	{0xB0, 0x22}, {0xCB, 0x00}, {0xB0, 0x23}, {0xCB, 0xD1},
	{0xB0, 0x27}, {0xCB, 0x42}, {0xB0, 0x28}, {0xCB, 0x43},
	{0xB0, 0x33}, {0xCB, 0xD1}, {0xB0, 0x37}, {0xCB, 0x02},
	{0xB0, 0x38}, {0xCB, 0x03}, {0xB0, 0x45}, {0xCB, 0x06},
	{0xB0, 0x05}, {0xF6, 0x59}
};

static const unsigned char SEQ_MCD_OFF_SET2[][2] = {
	{0xB0, 0x03}, {0xBB, 0x00}, {0xF4, 0x8B}
};

#endif

#ifdef CONFIG_LCD_HMT
#define S6E3HF2_DEFAULT_HMT_BRIGHTNESS			162
#define	S6E3HF2_HMT_OFF							0
#define S6E3HF2_HMT_ON							1

static const unsigned char S6E3HF2_SEQ_HMT_ON1[] = {	/* aid */
	0xB2,
	0x03, 0x13, 0x04, 0x10, 0x10, 0x00
};
static const unsigned char S6E3HF2_SEQ_HMT_ON2[] = {		/* porch */
	0xF3,
	0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x10
};
static const unsigned char S6E3HF2_SEQ_HMT_ON3[] = {		/* PASET Setting  */
	0x2B,
	0x00, 0x00, 0x09, 0xFF
};

static const unsigned char S6E3HF2_HF2_A2_IRC_off[2] = {0xB8, 0x00};

static const unsigned char S6E3HF2_SEQ_SELECT_ALPM[] = {
	0xBB,
	0xC4
};

static const unsigned char S6E3HF2_SEQ_SELECT_HLPM[] = {
	0xBB,
	0x54
};

static const unsigned char S6E3HF2_SEQ_2NIT_MODE_ON[] = {
	0x53, 0x03
};

static const unsigned char S6E3HF2_SEQ_40NIT_MODE_ON[] = {
	0x53, 0x02
};

static const unsigned char S6E3HF2_SEQ_NORMAL_MODE_ON[] = {
	0x53, 0x00
};

static const unsigned char S6E3HF2_SEQ_HMT_OFF1[] = {	/* aid */
	0xB2,
	0xA5, 0x30, 0x04, 0x10, 0x10, 0x40
};

static const unsigned char S6E3HF2_SEQ_HMT_AID_FORWARD1[] = {	/* G.Param */
	0xF2,
	0x67, 0x41, 0xC5, 0x0A, 0x06
};
static const unsigned char S6E3HF2_SEQ_HMT_AID_FORWARD2[] = {	/* G.Param */
	0xCB,
	0x18, 0x31, 0x81, 0x01, 0xF4, 0x26, 0x46, 0x00,
	0xE1, 0x06, 0x05, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x15, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x12,
	0xCE, 0x00, 0x00, 0xD1, 0x0D, 0x0F, 0x0B, 0x42,
	0x43, 0xC0, 0x11, 0x11, 0xD1, 0xD1, 0xD1, 0xD1,
	0xD1, 0x51, 0xD1, 0xD1, 0xCD, 0x0F, 0x0B
};

static const unsigned char S6E3HF2_SEQ_HMT_AID_REVERSE1[] = {	/* G.Param */
	0xF2,
	0x67, 0x41, 0xC5, 0x0E, 0x02
};

static const unsigned char S6E3HF2_SEQ_HMT_AID_REVERSE2[] = {	/* G.Param */
	0xCB,
	0x18, 0x31, 0x81, 0x01, 0xF0, 0x26, 0x46, 0x00,
	0xE1, 0x02, 0x0D, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x15, 0x99, 0x00, 0x00, 0x00, 0x00, 0x00,
	0x00, 0x00, 0x00, 0x00, 0x00, 0x14, 0x00, 0x12,
	0xCE, 0x00, 0x00, 0xD1, 0x0D, 0x0F, 0x0C, 0x42,
	0x43, 0xC0, 0x11, 0x11, 0xD1, 0xD1, 0xD1, 0xD1,
	0xD1, 0x51, 0xD1, 0xD1, 0xCD, 0x0F, 0x0C
};


#endif

#ifdef CONFIG_LCD_ALPM
static const unsigned char SEQ_ALPM2NIT_MODE_ON[] = {
	0x53, 0x23
};

static const unsigned char S6E3HF2_SEQ_NORMAL_MODE_ON[] = {
	0x53, 0x00
};

static const unsigned char SEQ_GLOBAL_PARAM_21[] = {
	0xB0,
	0x15
};
#endif


enum {
	S6E3HF2_HBM_INTER_OFF = 0,
	S6E3HF2_HBM_COLORBLIND_ON,
	S6E3HF2_HBM_GALLERY_ON,
};

enum {
	S6E3HF2_TEMP_ABOVE_0,		/* T > 0 */
	S6E3HF2_TEMP_UNDER_0,		/* -20 < T <= 0 */
	S6E3HF2_TEMP_UNDER_MINUS_20,	/* T <= -20 */
	S6E3HF2_TEMP_MAX
};

enum {
	S6E3HF2_IBRIGHTNESS_002NIT,
	S6E3HF2_IBRIGHTNESS_003NIT,
	S6E3HF2_IBRIGHTNESS_004NIT,
	S6E3HF2_IBRIGHTNESS_005NIT,
	S6E3HF2_IBRIGHTNESS_006NIT,

	S6E3HF2_IBRIGHTNESS_360NIT = 64,
	S6E3HF2_IBRIGHTNESS_382NIT,
	S6E3HF2_IBRIGHTNESS_407NIT,
	S6E3HF2_IBRIGHTNESS_433NIT,
	S6E3HF2_IBRIGHTNESS_461NIT,
	S6E3HF2_IBRIGHTNESS_491NIT,
	S6E3HF2_IBRIGHTNESS_517NIT,
	S6E3HF2_IBRIGHTNESS_545NIT,
	S6E3HF2_IBRIGHTNESS_600NIT,
	S6E3HF2_IBRIGHTNESS_HBM_MAX
};

static const char S6E3HF2_HBM_INTER_22TH_OFFSET[S6E3HF2_IBRIGHTNESS_HBM_MAX][S6E3HF2_TEMP_MAX] = {
	[S6E3HF2_IBRIGHTNESS_002NIT] =				{0x00,	0x04,	-0x01},
	[S6E3HF2_IBRIGHTNESS_003NIT] =				{0x00,	0x03,	-0x02},
	[S6E3HF2_IBRIGHTNESS_004NIT] =				{0x00,	0x02,	-0x03},
	[S6E3HF2_IBRIGHTNESS_005NIT] =				{0x00,	0x01,	-0x04},
	[S6E3HF2_IBRIGHTNESS_006NIT ... S6E3HF2_IBRIGHTNESS_360NIT] =	{0x00,	0x00,	-0x05},
	[S6E3HF2_IBRIGHTNESS_382NIT] =				{-0x02,	-0x02,	-0x02},
	[S6E3HF2_IBRIGHTNESS_407NIT] =				{-0x04,	-0x04,	-0x04},
	[S6E3HF2_IBRIGHTNESS_433NIT] =				{-0x06,	-0x06,	-0x06},
	[S6E3HF2_IBRIGHTNESS_461NIT] =				{-0x06,	-0x06,	-0x06},
	[S6E3HF2_IBRIGHTNESS_491NIT] =				{-0x06,	-0x06,	-0x06},
	[S6E3HF2_IBRIGHTNESS_517NIT] =				{-0x06,	-0x06,	-0x06},
	[S6E3HF2_IBRIGHTNESS_545NIT] =				{-0x06,	-0x06,	-0x06},
	[S6E3HF2_IBRIGHTNESS_600NIT] =				{-0x06,	-0x06,	-0x06}
};

#endif /* __S6E3HF2_PARAM_H__ */
