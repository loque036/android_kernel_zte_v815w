/* ZTE Kis II Max (V815W): FocalTech FT5206 on I2C bus 1 (0x38), reset GPIO57, EINT 1 on GPIO129.
 * Power rail, bus and key zones are those of the stock ZTE kernel. */
#ifndef TOUCHPANEL_H__
#define TOUCHPANEL_H__

#define TPD_TYPE_CAPACITIVE
#define TPD_I2C_NUMBER			1
#define TPD_WAKEUP_TRIAL		60
#define TPD_WAKEUP_DELAY		100

#define TPD_VELOCITY_CUSTOM_X		15
#define TPD_VELOCITY_CUSTOM_Y		20

#define TPD_POWER_SOURCE_CUSTOM		MT6323_POWER_LDO_VGP1	/* 2.8 V */
#define TPD_CLOSE_POWER_IN_SLEEP

#define TPD_DELAY			(2 * HZ / 100)
#define TPD_RES_X			480
#define TPD_RES_Y			800
#define TPD_CALIBRATION_MATRIX		{962, 0, 0, 0, 1600, 0, 0, 0};

/* Back, Home, Menu below the screen: centre x, centre y, width, height
 * (/sys/board_properties/virtualkeys.mtk-tpd on the stock kernel). */
#define TPD_HAVE_BUTTON
#define TPD_BUTTON_HEIGH		(100)
#define TPD_KEY_COUNT			3
#define TPD_KEYS			{KEY_BACK, KEY_HOMEPAGE, KEY_MENU}
#define TPD_KEYS_DIM			{{80, 900, 160, TPD_BUTTON_HEIGH}, \
					 {240, 900, 160, TPD_BUTTON_HEIGH}, \
					 {400, 900, 160, TPD_BUTTON_HEIGH}}

#endif /* TOUCHPANEL_H__ */
