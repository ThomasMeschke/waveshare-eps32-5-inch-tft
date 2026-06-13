#ifndef DISPLAY_DRIVER
#define DISPLAY_DRIVER

#include <Arduino.h>
#include <esp_lcd_panel_rgb.h>
#include <esp_lcd_panel_ops.h>
#include <Wire.h>

// ─── Display-Auflösung ────────────────────────────────────────────────────────
#define LCD_H_RES           800
#define LCD_V_RES           480

// ─── I2C ──────────────────────────────────────────────────────────────────────
#define I2C_SDA_PIN         8
#define I2C_SCL_PIN         9

// ─── CH422G Register (feste Adressen laut Datenblatt) ─────────────────────────
#define CH422G_REG_OUT      0x38  // Output-Register Pins 0-7
#define CH422G_REG_MODE     0x24  // Mode-Register

// ─── CH422G Pin-Belegung (laut esp_panel_board_custom_conf.h) ─────────────────
#define CH422G_PIN_LCD_RST  3
#define CH422G_PIN_LCD_BL   2

// ─── RGB-Pins ─────────────────────────────────────────────────────────────────
#define LCD_PIN_HSYNC   46
#define LCD_PIN_VSYNC    3
#define LCD_PIN_DE       5
#define LCD_PIN_PCLK     7

#define LCD_PIN_D0      14
#define LCD_PIN_D1      38
#define LCD_PIN_D2      18
#define LCD_PIN_D3      17
#define LCD_PIN_D4      10
#define LCD_PIN_D5      39
#define LCD_PIN_D6       0
#define LCD_PIN_D7      45
#define LCD_PIN_D8      48
#define LCD_PIN_D9      47
#define LCD_PIN_D10     21
#define LCD_PIN_D11      1
#define LCD_PIN_D12      2
#define LCD_PIN_D13     42
#define LCD_PIN_D14     41
#define LCD_PIN_D15     40

class DisplayDriver
{
    private:
        static uint8_t ch422g_output;
        static esp_lcd_panel_handle_t panel_handle;

        static void init_rgb_panel();

        void ch422g_init();
        void ch422g_write_pins(uint8_t val);
        void ch422g_set_pin(uint8_t pin, bool level);

    public:
        void initialize();
        esp_lcd_panel_handle_t getPanelHandle();
};

#endif