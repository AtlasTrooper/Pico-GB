
#pragma once

//#define NDEBUG
#ifndef MK_ILI9341_READ_AVAILABLE
# define MK_ILI9341_READ_AVAILABLE 0
#endif

#include <stdbool.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>

#define SCREEN_SIZE_X 320u
#define SCREEN_SIZE_Y 240u

#ifndef MADCATL_ORIENT
#define MADCATL_ORIENT 0x28
#endif

/*
ok check it so basically 

->0x80 gives us a vertical flip
->0x40 horizontal mirror
->0x20 row/col swap
->0x08 red/blue swap

*/

typedef enum {
	ILI9341_COLOR_MODE_FULL = 0,
	ILI9341_COLOR_MODE_8COLOR = 1
} ili9341_color_mode_e;

/**
Pin toggles:
 \param state (bool): 0 for lo, 1 for hi
*/
extern void mk_ili9341_set_rst(bool state);
extern void mk_ili9341_set_dc(bool state);
extern void mk_ili9341_set_cs(bool state);
extern void mk_ili9341_set_led(bool state);


//spi r/w
void mk_ili9341_spi_write8(const uint8_t* b, size_t len);
void mk_ili9341_spi_write16(const uint16_t *halfwords, size_t len);
#if MK_ILI9341_READ_AVAILABLE
extern uint16_t mk_ili9341_spi_read16(void);
#endif


//delay util func
extern void mk_ili9341_delay_ms(unsigned ms);

/*    Driver-api     */
unsigned mk_ili9341_init(void);

#if MK_ILI9341_READ_AVAILABLE
/**
 * Read the current line being driven by the LCD. Can help with tearing
 * mitigation.
 * \return Line driven by LCD.
 */
unsigned mk_ili9341_read_driving_line(void);
#endif

void mk_ili9341_set_window(uint16_t hor_start, uint16_t hor_end,
	uint16_t vert_start, uint16_t vert_end);

void mk_ili9341_write_pixels(const uint16_t *pixels, uint_fast16_t nmemb);
void mk_ili9341_invert_display(bool invert);
void mk_ili9341_write_pixels_start(void);
void mk_ili9341_write_pixels_end(void);
void mk_ili9341_display_control(bool invert, ili9341_color_mode_e colour_mode);

void mk_ili9341_exit(void);

void mk_ili9341_fill_rect(uint16_t x,uint16_t y,uint16_t w,uint16_t h,uint16_t color);

void mk_ili9341_fill(uint16_t color);

void mk_ili9341_pixel(uint16_t x,uint16_t y,uint16_t color);

void mk_ili9341_blit(uint16_t *fbuf,uint16_t x,uint16_t y,uint16_t w,uint16_t h);

void mk_ili9341_get_letter(uint16_t *fbuf,char letter,uint16_t color,uint16_t bgcolor);

void mk_ili9341_text(char *s,uint16_t x,uint16_t y,uint16_t color,uint16_t bgcolor);
