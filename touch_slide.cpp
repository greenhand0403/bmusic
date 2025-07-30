#include <stdio.h>
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include "driver/gpio.h"
#include "touch_slide.h"
#include "touchpad_obj.h"
static const char *TAG = "touch_slide";
static CTouchPadSlide *tp_slide = NULL;

#define TOUCH_SLIDE_0 TOUCH_PAD_NUM9
#define TOUCH_SLIDE_1 TOUCH_PAD_NUM7
#define TOUCH_SLIDE_2 TOUCH_PAD_NUM4
#define TOUCH_SLIDE_3 TOUCH_PAD_NUM9
#include <Arduino.h>

void evb_touch_seq_slide_handle(int pos)
{
    static int pos_prev = 0;
    if (pos_prev != pos && pos != 0xff)
    {
        pos_prev = pos;
        // ESP_LOGI(TAG, "slide pos evt[%d]", pos);//missing
        Serial.printf("slide pos evt[%d]\n", pos);
        onTouchSlidePos(pos);
    }
}
static void scope_task(void *paramater)
{
    uint8_t pos = 0;
    while (1)
    {
        pos = tp_slide->get_position();
        // evb_touch_slide_handle(pos);
        evb_touch_seq_slide_handle(pos);

        // 每隔 1 秒打印一次原始值和 滤波值
        static uint32_t last_log_time = 0;
        if (millis() - last_log_time > 1000)
        {
            // tp_slide->log_raw_value();
            // tp_slide->log_filtered_value();//比较准确
            last_log_time = millis();
        }

        vTaskDelay(50 / portTICK_RATE_MS);
    }
}
void evb_touch_seq_slide_init_then_run()
{
    const float variation[] = {DUPLEX_SLIDER_MAX_CHANGE_RATE_0,
                               DUPLEX_SLIDER_MAX_CHANGE_RATE_1,
                               DUPLEX_SLIDER_MAX_CHANGE_RATE_2,
                               DUPLEX_SLIDER_MAX_CHANGE_RATE_3};
    const touch_pad_t tps[] = {TOUCH_SLIDE_0,
                               TOUCH_SLIDE_1,
                               TOUCH_SLIDE_2,
                               TOUCH_SLIDE_3};
    tp_slide = new CTouchPadSlide(sizeof(tps) / sizeof(TOUCH_PAD_NUM4), tps, TOUCH_SEQ_SLIDE_PAD_RANGE, variation);
    xTaskCreate(scope_task, "scope", 1024 * 4, NULL, 3, NULL);
}
