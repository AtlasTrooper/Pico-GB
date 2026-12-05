#include "tw_9341.h"
#include <assert.h>

#define CMD_SOFTW_RESET 0x01u

#define CMD_SLEEP_IN 0x10u
#define CMD_SLEEP_OUT 0x11u

#define CMD_INVRT_IN 0x21u
#define CMD_INVRT_OUT 0x20u
#define CMD_GAMMA_SET 0x26u
#define CMD_DISPLAY_OFF 0x28u
#define CMD_DISPLAY_ON 0x29u
#define CMD_COLUMN_ADDR_SET 0x2Au
#define CMD_PAGE_SET 0x2Bu
#define CMD_MEM_WR 0x2Cu
#define CMD_MADCTL 0x36u
#define CMD_VERTICAL_SCRL 0x37u
#define CMD_IDLE_OFF 0x38u
#define CMD_IDLE_ON 0x39u
#define CMD_PIXEL_FMT 0x3Au
#define CMD_FRAME_RATE 0xB1u
#define CMD_DISPLAY_CTL 0xB6u

#define CMD_POW_CTL_1 0xC0u
#define CMD_POW_CTL_2 0xC1u

#define CMD_VCOM_1 0xC5u
#define CMD_VCOM_2 0xC7u

#define CMD_GAMMA_CORRECTION_POS 0xE0u
#define CMD_GAMMA_CORRECTION_NEG 0xE1u

static void send_cmd(uint8_t cmd, const uint8_t* args, int argc) {
    mk_ili9341_set_cs(0);
    mk_ili9341_set_dc(0); //next byte is a command
    mk_ili9341_spi_write8(&cmd, 1); //sending single command byte
    if(argc > 0) {
        mk_ili9341_set_dc(1);
        mk_ili9341_spi_write8(args, argc);
        
    }
    mk_ili9341_set_cs(1);
}

static void send_cmd_paramless(uint8_t cmd) {
    send_cmd(cmd, NULL, 0);
}

static const uint8_t initcmd[] = {
  0xEF, 3, 0x03, 0x80, 0x02,               // Vendor power/timing setup
  0xCF, 3, 0x00, 0xC1, 0x30,               // Power control B
  0xED, 4, 0x64, 0x03, 0x12, 0x81,         // Power on sequence control
  0xE8, 3, 0x85, 0x00, 0x78,               // Driver timing control A
  0xCB, 5, 0x39, 0x2C, 0x00, 0x34, 0x02,   // Power control A
  0xF7, 1, 0x20,                           // Pump ratio control
  0xEA, 2, 0x00, 0x00,                     // Driver timing control B
  CMD_POW_CTL_1     , 1, 0x23,             // Power control VRH[5:0]
  CMD_POW_CTL_2     , 1, 0x10,             // Power control SAP[2:0];BT[3:0]
  CMD_VCOM_1        , 2, 0x3e, 0x28,       // VCM control
  CMD_VCOM_2        , 1, 0x86,             // VCM control 2
  CMD_MADCTL           , 1, MADCTL_ORIENT,// Orientation (landscape)
  CMD_VERTICAL_SCRL , 1, 0x00,             // Vertical scroll zero
  CMD_PIXEL_FMT     , 1, 0x55,             // 16 bits per pixel
  CMD_FRAME_RATE    , 2, 0x00, 0x18,       // Frame rate
  CMD_DISPLAY_CTL   , 3, 0x08, 0x82, 0x27, // Display function control
  0xF2, 1, 0x00,                           // 3Gamma function disable
  CMD_GAMMA_SET     , 1, 0x01,             // Gamma curve selected
  CMD_GAMMA_CORRECTION_POS, 15, 0x0F, 0x31, 0x2B, 0x0C, 0x0E, 0x08,
    0x4E, 0xF1, 0x37, 0x07, 0x10, 0x03, 0x0E, 0x09, 0x00,
  CMD_GAMMA_CORRECTION_NEG, 15, 0x00, 0x0E, 0x14, 0x03, 0x11, 0x07,
    0x31, 0xC1, 0x48, 0x08, 0x0F, 0x0C, 0x31, 0x36, 0x0F,
  CMD_INVRT_OUT     , 0,                   // Inversion off
  CMD_SLEEP_OUT     , 0x80,                // Exit sleep, then wait
  CMD_DISPLAY_ON    , 0x80,                // Display on, then wait
  0x00                                     // End of list
};

unsigned mk_ili9341_init(void) {
    mk_ili9341_set_rst(1);
    mk_ili9341_set_cs(1);
    mk_ili9341_set_dc(1);
    mk_ili9341_set_led(0);
    mk_ili9341_delay_ms(1);

    mk_ili9341_set_rst(0);
    mk_ili9341_delay_ms(10);
    mk_ili9341_set_rst(1);
    mk_ili9341_delay_ms(120);
    send_cmd_paramless(CMD_SOFTW_RESET);
    mk_ili9341_delay_ms(150);

    //loop over a potential n commands, acquire params, send and move the ptr
    const uint8_t* hunter = initcmd;
    while(*hunter != 0x00){
        uint8_t cmd_byte = *hunter++;
        uint8_t count_byte = *hunter++;
        uint8_t param_count = count_byte & 0x7F;
        send_cmd(cmd_byte, hunter, param_count);
        hunter += param_count;
        if(count_byte & 0x80)   mk_ili9341_delay_ms(150);
    }

    mk_ili9341_set_window(0, SCREEN_SIZE_X-1, 0, SCREEN_SIZE_Y-1);

    mk_ili9341_set_led(1);

    return 0;
}

void mk_ili9341_set_window(uint16_t hor_start, uint16_t hor_end,
	uint16_t vert_start, uint16_t vert_end)
{
	assert(hor_start <= hor_end);
	assert(hor_end < SCREEN_SIZE_X);
	assert(vert_start <= vert_end);
	assert(vert_end < SCREEN_SIZE_Y);

    //positions where we can write on the screen, col and row basically
    const uint8_t x_buff[4] = {
        (hor_start>>8), (hor_start & 0xFF),
        (hor_end>>8), (hor_end & 0xFF)
    };

    send_cmd(CMD_COLUMN_ADDR_SET, x_buff, 4);

    const uint8_t y_buff[4] = {
        (vert_start>>8), (vert_start & 0xFF),
        (vert_end>>8), (vert_end & 0xFF)
    };

    send_cmd(CMD_PAGE_SET, y_buff, 4);


}

void mk_ili9341_write_pixels(const uint16_t *pixels, size_t nmemb) {
   assert(pixels != NULL && nmemb > 0);
   mk_ili9341_write_pixels_start();
   mk_ili9341_spi_write16(pixels, nmemb);
   mk_ili9341_write_pixels_end();

}

void mk_ili9341_write_pixels_start(void) {
    const uint8_t memWr = CMD_MEM_WR;
    mk_ili9341_set_cs(0);
    mk_ili9341_set_dc(0);
    mk_ili9341_spi_write8(&memWr, 1);
    mk_ili9341_set_dc(1);
}
void mk_ili9341_write_pixels_end(void) {
    mk_ili9341_set_cs(1);
}

