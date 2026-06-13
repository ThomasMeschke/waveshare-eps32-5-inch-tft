#include <Arduino.h>
#include <lvgl.h>

#include "display-driver.h"

// ─── LVGL ─────────────────────────────────────────────────────────────────────
static lv_disp_draw_buf_t draw_buf;
static lv_color_t *buf1 = NULL;
static lv_color_t *buf2 = NULL;

DisplayDriver displayDriver;

void flush_cb(lv_disp_drv_t *drv, const lv_area_t *area, lv_color_t *color_map) {
    esp_lcd_panel_draw_bitmap(displayDriver.getPanelHandle(),
                              area->x1, area->y1,
                              area->x2 + 1, area->y2 + 1,
                              color_map);
    lv_disp_flush_ready(drv);
}

void setup() {
    Serial.begin(115200);
    delay(1000);
    Serial.printf("PSRAM: %d bytes\n", ESP.getPsramSize());

    displayDriver.initialize();

    // LVGL
    lv_init();

    // 40 = wir rendern 40 Pixel-Zeilen auf einmal
    // Der Wert ist variabel und kann theoretisch auch auf LCD_V_RES gesetzt werden.
    // lv_color_t ist bei RGB5652 Byte pro Pixel. Der Ganze Screen wären also
    // 800 x 480 x 2 = 768 KB pro Buffer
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