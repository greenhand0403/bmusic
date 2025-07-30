#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "esp_system.h"
#include "touchpad_obj.h"
#include "esp_log.h"
#include <Arduino.h>

CTouchPadSlide::CTouchPadSlide(uint8_t num, const touch_pad_t *tps, uint32_t pos_range, const float *p_sensitivity)
{
    m_tp_slide_handle = iot_tp_slide_create(num, tps, pos_range, p_sensitivity);
}

CTouchPadSlide::~CTouchPadSlide()
{
    iot_tp_slide_delete(m_tp_slide_handle);
    m_tp_slide_handle = NULL;
}

uint8_t CTouchPadSlide::get_position()
{
    return iot_tp_slide_position(m_tp_slide_handle);
}
static inline tp_slide_t *get_slide_handle(tp_slide_handle_t handle)
{
    return (tp_slide_t *)handle;
}
void CTouchPadSlide::log_raw_value()
{
    uint16_t raw_value = 0; // 注意：touch_pad_read_raw_data 返回 uint16_t
    tp_slide_t *slide = get_slide_handle(m_tp_slide_handle);
    for (uint8_t i = 0; i < slide->tp_num; i++)
    {
        tp_read_raw(slide->tp_handles[i], &raw_value);
        Serial.printf("raw value[%d] = %d\n", i, raw_value);
        // ESP_LOGI(TAG, "raw value[%d] = %d", i, raw_value);
    }
}

void CTouchPadSlide::log_filtered_value()
{
    uint16_t filtered_value = 0; // 注意：iot_tp_read 返回 uint16_t
    tp_slide_t *slide = get_slide_handle(m_tp_slide_handle);
    for (uint8_t i = 0; i < slide->tp_num; i++)
    {
        iot_tp_read(slide->tp_handles[i], &filtered_value); // 使用 iot_tp_read 而非 tp_read_filtered
        Serial.printf("filtered value[%d] = %d\n", i, filtered_value);
        // ESP_LOGI(TAG, "filtered value[%d] = %d", i, filtered_value);
    }
}