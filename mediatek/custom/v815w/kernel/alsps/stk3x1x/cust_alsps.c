/* ZTE Kis II Max (V815W): STK3x1x light/proximity sensor on I2C bus 1, address 0x48.
 * Levels, values and proximity thresholds are those of the stock ZTE kernel. */
#include <linux/types.h>
#include <mach/mt_pm_ldo.h>
#include <cust_alsps.h>

static struct alsps_hw cust_alsps_hw = {
	.i2c_num	= 1,
	.polling_mode_ps = 0,		/* interrupt (EINT 4) */
	.polling_mode_als = 1,
	.power_id	= MT65XX_POWER_NONE,
	.power_vol	= VOL_DEFAULT,
	.i2c_addr	= {0x90, 0x00, 0x00, 0x00},
	.als_level	= {6, 12, 56, 78, 108, 174, 270, 360, 660, 1116, 1500, 2040, 3120, 6144, 9216, 65535},
	.als_value	= {10, 40, 65, 90, 145, 225, 300, 550, 930, 1250, 1700, 2600, 5120, 7680, 10240, 10240},
	.ps_threshold_high = 1700,
	.ps_threshold_low = 1500,
};

struct alsps_hw *get_cust_alsps_hw(void)
{
	return &cust_alsps_hw;
}
