/*
 * ZTE Kis II Max (V815W) panel: TXD module with an ILI9806E, 480x800 MIPI DSI video mode.
 *
 * The parameters and command tables are those of the stock ZTE kernel (3.4.67, 2015-01-19),
 * read from its compiled ili9806e_wvga_dsi_vdo_v815w_txd driver. The bootloader (lk) turns
 * the panel on at boot; the kernel driver runs on suspend and resume.
 */
#ifdef BUILD_LK
#include <string.h>
#else
#include <linux/string.h>
#endif
#include "lcm_drv.h"

#define FRAME_WIDTH		(480)
#define FRAME_HEIGHT		(800)

/* The stock driver used 0xAB for a delay and 0xAA as the end marker. */
#define REGFLAG_DELAY		0xAB
#define REGFLAG_END_OF_TABLE	0xAA

static LCM_UTIL_FUNCS lcm_util;

#define SET_RESET_PIN(v)	(lcm_util.set_reset_pin((v)))
#define MDELAY(n)		(lcm_util.mdelay(n))
#define dsi_set_cmdq_V2(cmd, count, ppara, force_update) \
	lcm_util.dsi_set_cmdq_V2(cmd, count, ppara, force_update)

struct LCM_setting_table {
	unsigned char cmd;
	unsigned char count;
	unsigned char para_list[64];
};

static struct LCM_setting_table lcm_initialization_setting[] = {
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x01}},
	{0x08, 1, {0x10}},
	{0x21, 1, {0x01}},
	{0x30, 1, {0x02}},
	{0x31, 1, {0x02}},
	{0x50, 1, {0x78}},
	{0x51, 1, {0x78}},
	{0x52, 1, {0x00}},
	{0x53, 1, {0x81}},
	{0x60, 1, {0x05}},
	{0x61, 1, {0x00}},
	{0x62, 1, {0x06}},
	{0x63, 1, {0x03}},
	{0x40, 1, {0x15}},
	{0x41, 1, {0x45}},
	{0x42, 1, {0x03}},
	{0x43, 1, {0x09}},
	{0x44, 1, {0x06}},
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x01}},
	{0xA0, 1, {0x00}},
	{0xA1, 1, {0x05}},
	{0xA2, 1, {0x0B}},
	{0xA3, 1, {0x11}},
	{0xA4, 1, {0x0A}},
	{0xA5, 1, {0x1A}},
	{0xA6, 1, {0x08}},
	{0xA7, 1, {0x08}},
	{0xA8, 1, {0x02}},
	{0xA9, 1, {0x07}},
	{REGFLAG_END_OF_TABLE, 0x00, {}},
	{REGFLAG_DELAY, 1, {}},
	{0xAC, 1, {0x0F}},
	{0xAD, 1, {0x2D}},
	{0xAE, 1, {0x27}},
	{0xAF, 1, {0x00}},
	{0xC0, 1, {0x00}},
	{0xC1, 1, {0x05}},
	{0xC2, 1, {0x0B}},
	{0xC3, 1, {0x10}},
	{0xC4, 1, {0x09}},
	{0xC5, 1, {0x1A}},
	{0xC6, 1, {0x08}},
	{0xC7, 1, {0x08}},
	{0xC8, 1, {0x03}},
	{0xC9, 1, {0x07}},
	{0xCA, 1, {0x06}},
	{0xCB, 1, {0x05}},
	{0xCC, 1, {0x0F}},
	{0xCD, 1, {0x2C}},
	{0xCE, 1, {0x27}},
	{0xCF, 1, {0x00}},
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x06}},
	{0x00, 1, {0x3C}},
	{0x01, 1, {0x06}},
	{0x02, 1, {0x00}},
	{0x03, 1, {0x00}},
	{0x04, 1, {0x0D}},
	{0x05, 1, {0x0D}},
	{0x06, 1, {0x80}},
	{0x07, 1, {0x04}},
	{0x08, 1, {0x03}},
	{0x09, 1, {0x00}},
	{0x0A, 1, {0x00}},
	{0x0B, 1, {0x00}},
	{0x0C, 1, {0x0D}},
	{0x0D, 1, {0x0D}},
	{0x0E, 1, {0x00}},
	{0x0F, 1, {0x00}},
	{0x10, 1, {0x50}},
	{0x11, 1, {0xD0}},
	{0x12, 1, {0x00}},
	{0x13, 1, {0x00}},
	{0x14, 1, {0x00}},
	{0x15, 1, {0xC0}},
	{0x16, 1, {0x08}},
	{0x17, 1, {0x00}},
	{0x18, 1, {0x00}},
	{0x19, 1, {0x00}},
	{0x1A, 1, {0x00}},
	{0x1B, 1, {0x00}},
	{0x1C, 1, {0x48}},
	{0x1D, 1, {0x00}},
	{0x20, 1, {0x01}},
	{0x21, 1, {0x23}},
	{0x22, 1, {0x45}},
	{0x23, 1, {0x67}},
	{0x24, 1, {0x01}},
	{0x25, 1, {0x23}},
	{0x26, 1, {0x45}},
	{0x27, 1, {0x67}},
	{0x30, 1, {0x13}},
	{0x31, 1, {0x22}},
	{0x32, 1, {0xDD}},
	{0x33, 1, {0xCC}},
	{0x34, 1, {0xBB}},
	{0x35, 1, {0xAA}},
	{0x36, 1, {0x22}},
	{0x37, 1, {0x26}},
	{0x38, 1, {0x72}},
	{0x39, 1, {0xFF}},
	{0x3A, 1, {0x22}},
	{0x3B, 1, {0xEE}},
	{0x3C, 1, {0x22}},
	{0x3D, 1, {0x22}},
	{0x3E, 1, {0x22}},
	{0x3F, 1, {0x22}},
	{0x40, 1, {0x22}},
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x07}},
	{0x17, 1, {0x02}},
	{0x06, 1, {0x03}},
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x00}},
	{0x11, 1, {0x00}},
	{REGFLAG_DELAY, 125, {}},
	{0x29, 1, {0x00}},
	{REGFLAG_DELAY, 20, {}},
	{0x3A, 1, {0x66}},
	{0x36, 1, {0x00}},
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x08}},
	{REGFLAG_END_OF_TABLE, 0x00, {}},
};

static struct LCM_setting_table lcm_deep_sleep_mode_in_setting[] = {
	{0xFF, 5, {0xFF, 0x98, 0x06, 0x04, 0x00}},
	{0x28, 0, {}},
	{REGFLAG_DELAY, 120, {}},
	{0x10, 0, {}},
	{REGFLAG_DELAY, 20, {}},
	{REGFLAG_END_OF_TABLE, 0x00, {}},
};

static void push_table(struct LCM_setting_table *table, unsigned int count)
{
	unsigned int i;

	for (i = 0; i < count; i++) {
		switch (table[i].cmd) {
		case REGFLAG_DELAY:
			MDELAY(table[i].count);
			break;
		case REGFLAG_END_OF_TABLE:
			break;
		default:
			dsi_set_cmdq_V2(table[i].cmd, table[i].count,
					table[i].para_list, 1);
		}
	}
}

static void lcm_set_util_funcs(const LCM_UTIL_FUNCS *util)
{
	memcpy(&lcm_util, util, sizeof(LCM_UTIL_FUNCS));
}

static void lcm_get_params(LCM_PARAMS *params)
{
	memset(params, 0, sizeof(LCM_PARAMS));

	params->type = LCM_TYPE_DSI;
	params->width = FRAME_WIDTH;
	params->height = FRAME_HEIGHT;

	params->dbi.te_mode = LCM_DBI_TE_MODE_VSYNC_ONLY;
	params->dbi.te_edge_polarity = LCM_POLARITY_RISING;

	params->dsi.mode = SYNC_PULSE_VDO_MODE;
	params->dsi.LANE_NUM = LCM_TWO_LANE;
	params->dsi.data_format.color_order = LCM_COLOR_ORDER_RGB;
	params->dsi.data_format.trans_seq = LCM_DSI_TRANS_SEQ_MSB_FIRST;
	params->dsi.data_format.padding = LCM_DSI_PADDING_ON_LSB;
	params->dsi.data_format.format = LCM_DSI_FORMAT_RGB888;
	params->dsi.intermediat_buffer_num = 2;
	params->dsi.PS = LCM_PACKED_PS_24BIT_RGB888;
	params->dsi.word_count = FRAME_WIDTH * 3;

	params->dsi.vertical_sync_active = 4;
	params->dsi.vertical_backporch = 16;
	params->dsi.vertical_frontporch = 20;
	params->dsi.vertical_active_line = FRAME_HEIGHT;
	params->dsi.horizontal_sync_active = 10;
	params->dsi.horizontal_backporch = 40;
	params->dsi.horizontal_frontporch = 40;
	params->dsi.horizontal_blanking_pixel = 80;
	params->dsi.horizontal_active_pixel = FRAME_WIDTH;

	params->dsi.pll_div1 = 1;
	params->dsi.pll_div2 = 1;
	params->dsi.fbk_div = 28;
}

static void lcm_reset(unsigned int low_ms)
{
	SET_RESET_PIN(1);
	MDELAY(20);
	SET_RESET_PIN(0);
	MDELAY(low_ms);
	SET_RESET_PIN(1);
	MDELAY(120);
}

static void lcm_init(void)
{
	lcm_reset(30);
	push_table(lcm_initialization_setting,
		   sizeof(lcm_initialization_setting) / sizeof(struct LCM_setting_table));
}

static void lcm_suspend(void)
{
	push_table(lcm_deep_sleep_mode_in_setting,
		   sizeof(lcm_deep_sleep_mode_in_setting) / sizeof(struct LCM_setting_table));
	lcm_reset(50);
}

static void lcm_resume(void)
{
	lcm_init();
}

LCM_DRIVER ili9806e_wvga_dsi_vdo_v815w_txd_lcm_drv = {
	.name		= "ili9806e_wvga_dsi_vdo_v815w_txd",
	.set_util_funcs	= lcm_set_util_funcs,
	.get_params	= lcm_get_params,
	.init		= lcm_init,
	.suspend	= lcm_suspend,
	.resume		= lcm_resume,
};
