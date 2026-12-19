#ifndef __SSD1306_CONF_H__
#define __SSD1306_CONF_H__

/* STM32F103C8T6 */
#define STM32F1

/* I2C mode */
#define SSD1306_USE_I2C

/* I2C port and 8-bit address used by HAL */
#define SSD1306_I2C_PORT        hi2c1
#define SSD1306_I2C_ADDR        (0x3C << 1)

/* Fonts: include only the ones used by the example */
#define SSD1306_INCLUDE_FONT_6x8
#define SSD1306_INCLUDE_FONT_7x10

/* Optional:
 * #define SSD1306_INCLUDE_FONT_11x18
 * #define SSD1306_INCLUDE_FONT_16x26
 * #define SSD1306_INCLUDE_FONT_16x24
 * #define SSD1306_INCLUDE_FONT_16x15
 */

/* Optional mirror / inverse settings:
 * #define SSD1306_MIRROR_VERT
 * #define SSD1306_MIRROR_HORIZ
 * #define SSD1306_INVERSE_COLOR
 */

/* Default 128x64; uncomment if your module differs */
/* #define SSD1306_X_OFFSET 2 */
/* #define SSD1306_WIDTH 128 */
/* #define SSD1306_HEIGHT 64 */

#endif
