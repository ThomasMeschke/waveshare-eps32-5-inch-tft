#include "display-driver.h"

uint8_t DisplayDriver::ch422g_output = 0xFF;
esp_lcd_panel_handle_t DisplayDriver::panel_handle = NULL;

void DisplayDriver::initialize() {
    // CH422G initialisieren – alle Pins HIGH (Backlight AN, Reset HIGH)
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    ch422g_init();
    delay(10);

    // LCD Reset-Sequenz
    ch422g_set_pin(CH422G_PIN_LCD_RST, false);
    delay(10);
    ch422g_set_pin(CH422G_PIN_LCD_RST, true);
    delay(100);
    init_rgb_panel();

    // Backlight einschalten
    ch422g_set_pin(CH422G_PIN_LCD_BL, true);
}

esp_lcd_panel_handle_t DisplayDriver::getPanelHandle() {
    return panel_handle;
}

void DisplayDriver::init_rgb_panel() {
    esp_lcd_rgb_panel_config_t cfg = {};
    cfg.clk_src                       = LCD_CLK_SRC_PLL160M;
    cfg.timings.pclk_hz               = 16000000;
    cfg.timings.h_res                 = LCD_H_RES;
    cfg.timings.v_res                 = LCD_V_RES;
    cfg.timings.hsync_pulse_width     = 4;
    cfg.timings.hsync_back_porch      = 8;
    cfg.timings.hsync_front_porch     = 8;
    cfg.timings.vsync_pulse_width     = 4;
    cfg.timings.vsync_back_porch      = 16;
    cfg.timings.vsync_front_porch     = 16;
    cfg.timings.flags.pclk_active_neg = true;
    cfg.data_width                    = 16;
    cfg.psram_trans_align             = 64;
    cfg.hsync_gpio_num                = LCD_PIN_HSYNC;
    cfg.vsync_gpio_num                = LCD_PIN_VSYNC;
    cfg.de_gpio_num                   = LCD_PIN_DE;
    cfg.pclk_gpio_num                 = LCD_PIN_PCLK;
    cfg.disp_gpio_num                 = GPIO_NUM_NC;
    cfg.data_gpio_nums[0]             = LCD_PIN_D0;
    cfg.data_gpio_nums[1]             = LCD_PIN_D1;
    cfg.data_gpio_nums[2]             = LCD_PIN_D2;
    cfg.data_gpio_nums[3]             = LCD_PIN_D3;
    cfg.data_gpio_nums[4]             = LCD_PIN_D4;
    cfg.data_gpio_nums[5]             = LCD_PIN_D5;
    cfg.data_gpio_nums[6]             = LCD_PIN_D6;
    cfg.data_gpio_nums[7]             = LCD_PIN_D7;
    cfg.data_gpio_nums[8]             = LCD_PIN_D8;
    cfg.data_gpio_nums[9]             = LCD_PIN_D9;
    cfg.data_gpio_nums[10]            = LCD_PIN_D10;
    cfg.data_gpio_nums[11]            = LCD_PIN_D11;
    cfg.data_gpio_nums[12]            = LCD_PIN_D12;
    cfg.data_gpio_nums[13]            = LCD_PIN_D13;
    cfg.data_gpio_nums[14]            = LCD_PIN_D14;
    cfg.data_gpio_nums[15]            = LCD_PIN_D15;
    cfg.flags.fb_in_psram             = true;

    ESP_ERROR_CHECK(esp_lcd_new_rgb_panel(&cfg, &panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_reset(panel_handle));
    ESP_ERROR_CHECK(esp_lcd_panel_init(panel_handle));
}

void DisplayDriver::ch422g_init() {
    // first set output value, then activate mode
    Wire.beginTransmission(CH422G_REG_OUT);
    Wire.write(ch422g_output);
    Wire.endTransmission();

    delay(10);

    Wire.beginTransmission(CH422G_REG_MODE);
    Wire.write(0x01); // activate output mode
    Wire.endTransmission();
}

void DisplayDriver::ch422g_write_pins(uint8_t val) {
    Wire.beginTransmission(CH422G_REG_OUT);
    Wire.write(val);
    Wire.endTransmission();
    ch422g_output = val;
}

void DisplayDriver::ch422g_set_pin(uint8_t pin, bool level) {
    if (level)
        ch422g_output |=  (1 << pin);
    else
        ch422g_output &= ~(1 << pin);

    ch422g_write_pins(ch422g_output);
}
