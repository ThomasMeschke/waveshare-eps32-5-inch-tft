#include <Arduino.h>
#include <lvgl.h>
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

static uint8_t ch422g_output = 0xFF;

void ch422g_init() {
    // Erst Output-Wert setzen, dann Mode aktivieren
    Wire.beginTransmission(CH422G_REG_OUT);
    Wire.write(ch422g_output);
    Wire.endTransmission();
    delay(10);
    Wire.beginTransmission(CH422G_REG_MODE);
    Wire.write(0x01);  // Output-Mode aktivieren
    Wire.endTransmission();
}

void ch422g_write_pins(uint8_t val) {
    Wire.beginTransmission(CH422G_REG_OUT);
    Wire.write(val);
    Wire.endTransmission();
    ch422g_output = val;
}

void ch422g_set_pin(uint8_t pin, bool level) {
    if (level)
        ch422g_output |=  (1 << pin);
    else
        ch422g_output &= ~(1 << pin);

    ch422g_write_pins(ch422g_output);
}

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

// ─── LVGL ─────────────────────────────────────────────────────────────────────
static esp_lcd_panel_handle_t panel_handle = NULL;
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1 = NULL;
static lv_color_t *buf2 = NULL;

void flush_cb(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_map) {
    esp_lcd_panel_draw_bitmap(panel_handle,
                              area->x1, area->y1,
                              area->x2 + 1, area->y2 + 1,
                              color_map);
    lv_disp_flush_ready(drv);
}

// ─── RGB Panel Init ───────────────────────────────────────────────────────────
static void init_rgb_panel(void) {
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

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.printf("PSRAM: %d bytes\n", ESP.getPsramSize());

    // CH422G initialisieren – alle Pins HIGH (Backlight AN, Reset HIGH)
    Wire.begin(I2C_SDA_PIN, I2C_SCL_PIN);
    ch422g_init();
    delay(10);

    // LCD Reset-Sequenz
    ch422g_set_pin(CH422G_PIN_LCD_RST, false);
    delay(10);
    ch422g_set_pin(CH422G_PIN_LCD_RST, true);
    delay(100);

    Serial.println("Init RGB Panel...");
    init_rgb_panel();
    Serial.println("RGB Panel OK");

    // Backlight einschalten
    ch422g_set_pin(CH422G_PIN_LCD_BL, true);
    Serial.println("Backlight ON");

    // LVGL
    lv_init();

    // 40 = wir rendern 40 Pixel-Zeilen auf einmal
    // Der Wert ist variabel und kann theoretisch auch auf LCD_V_RES gesetzt werden.
    // lv_color_t ist bei RGB5652 Byte pro Pixel. Der Ganze Screen wären also
    // 800 x 480 x 2 =768 KB pro Buffer,
    buf1 = (lv_color_t*) heap_caps_malloc(
        LCD_H_RES * 40 * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);
    buf2 = (lv_color_t*) heap_caps_malloc(
        LCD_H_RES * 40 * sizeof(lv_color_t), MALLOC_CAP_SPIRAM);

    if (!buf1 || !buf2) {
        Serial.println("FEHLER: Buffer Allokation fehlgeschlagen!");
        while(1);
    }

    lv_disp_draw_buf_init(&draw_buf, buf1, buf2, LCD_H_RES * 40);

    static lv_disp_drv_t disp_drv;
    lv_disp_drv_init(&disp_drv);
    disp_drv.hor_res  = LCD_H_RES;
    disp_drv.ver_res  = LCD_V_RES;
    disp_drv.flush_cb = flush_cb;
    disp_drv.draw_buf = &draw_buf;

    // auf 1 setzen, wenn full refresh gebraucht wird,
    // bspw. wenn die Buffer die ganzen 800 x 480 fassen sollen.
    disp_drv.full_refresh = 0;

    lv_disp_drv_register(&disp_drv);

    // Hintergrund blau
    lv_obj_set_style_bg_color(lv_scr_act(), lv_color_hex(0x0000FF), LV_PART_MAIN);
    lv_obj_set_style_bg_opa(lv_scr_act(), LV_OPA_COVER, LV_PART_MAIN);

    // Label erstellen
    lv_obj_t *label = lv_label_create(lv_scr_act());
    lv_label_set_text(label, "Hello LVGL!");
    lv_obj_align(label, LV_ALIGN_CENTER, 0, 0);

    // Text weiß
    lv_obj_set_style_text_color(label, lv_color_hex(0xFFFFFF), LV_PART_MAIN);
    lv_obj_set_style_text_font(label, &lv_font_montserrat_28, _LV_STYLE_STATE_CMP_SAME);

    Serial.println("Setup fertig!");
}

void loop() {
    lv_tick_inc(5);
    lv_timer_handler();
    delay(5);
}