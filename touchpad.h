// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_0 0.2011
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_1 0.1378
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_2 0.1634
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_3 0.2010
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_0 0.1810 // 0.2011 * 0.9 ≈ 0.18099 → 四舍五入
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_1 0.1240 // 0.1378 * 0.9 ≈ 0.12402
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_2 0.1471 // 0.1634 * 0.9 ≈ 0.14706
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_3 0.1809 // 0.2010 * 0.9 = 0.1809
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_0 0.1609 // 0.2011×0.8 ≈ 0.16088 → 四舍五入
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_1 0.1102 // 0.1378×0.8 ≈ 0.11024
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_2 0.1307 // 0.1634×0.8 ≈ 0.13072
// #define DUPLEX_SLIDER_MAX_CHANGE_RATE_3 0.1608 // 0.2010×0.8 = 0.1608
/* 优化后的触摸阈值（原始值×0.9）*/
#define DUPLEX_SLIDER_MAX_CHANGE_RATE_0    0.1922   // 0.1708 × 1.125 ≈ 0.1922 (原始值: ~0.2011)
#define DUPLEX_SLIDER_MAX_CHANGE_RATE_1    0.1838   // 0.1634 × 1.125 ≈ 0.1838 (原始值: ~0.2010)
#define DUPLEX_SLIDER_MAX_CHANGE_RATE_2    0.1791   // 0.1592 × 1.125 ≈ 0.1791 (原始值: ~0.1980)
#define DUPLEX_SLIDER_MAX_CHANGE_RATE_3    0.1922   // 0.1708 × 1.125 ≈ 0.1922 (原始值: ~0.2011)
#define TOUCH_SEQ_SLIDE_PAD_RANGE 100 // the position range of slide

#ifndef _IOT_TOUCHPAD_H_
#define _IOT_TOUCHPAD_H_
#include "esp_log.h"
#include "driver/touch_pad.h"
#include "sdkconfig.h"

#ifdef CONFIG_DATA_SCOPE_DEBUG
#include "touch_tune_tool.h"
#endif

#ifdef __cplusplus
extern "C" {
#endif

typedef void *tp_handle_t;
typedef void *tp_slide_handle_t;

typedef void (* tp_cb)(void *);           /**< callback function of touchpad */

typedef enum {
    TOUCHPAD_CB_PUSH = 0,        /**< touch pad push callback */
    TOUCHPAD_CB_RELEASE,         /**< touch pad release callback */
    TOUCHPAD_CB_TAP,             /**< touch pad quick tap callback */
    TOUCHPAD_CB_SLIDE,           /**< touch pad slide type callback */
    TOUCHPAD_CB_MAX,
} tp_cb_type_t;

/**
  * @brief create single button device
  *
  * @param touch_pad_num Reference touch_pad_t structure
  * @param sensitivity The max change rate of the reading value when a touch event occurs.
  *         i.e., (non-trigger value - trigger value) / non-trigger value.
  *         Decreasing this threshold appropriately gives higher sensitivity.
  *         If the value is less than 0.1 (10%), leave at least 4 decimal places.
  *
  * @return
  *     tp_handle_t: Touch pad handle.
  */
tp_handle_t iot_tp_create(touch_pad_t touch_pad_num, float sensitivity);

/**
  * @brief delete touchpad device
  *
  * @param tp_handle Touch pad handle.
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_delete(tp_handle_t tp_handle);

/**
  * @brief add callback function
  *
  * @param tp_handle Touch pad handle.
  * @param cb_type the type of callback to be added
  * @param cb the callback function
  * @param arg the argument of callback function
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: fail
  */
esp_err_t iot_tp_add_cb(tp_handle_t tp_handle, tp_cb_type_t cb_type, tp_cb cb, void  *arg);

/**
  * @brief set serial trigger
  *
  * @param tp_handle Touch pad handle.
  * @param trigger_thres_sec serial event would be trigger after trigger_thres_sec seconds
  * @param interval_ms event would be trigger every interval_ms
  * @param cb the callback function
  * @param arg the argument of callback function
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: fail
  */
esp_err_t iot_tp_set_serial_trigger(tp_handle_t tp_handle, uint32_t trigger_thres_sec, uint32_t interval_ms, tp_cb cb, void *arg);

/**
  * @brief add custom callback function
  *
  * @param tp_handle Touch pad handle.
  * @param press_sec the callback function would be called after pointed seconds
  * @param cb the callback function
  * @param arg the argument of callback function
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: fail
  */
esp_err_t iot_tp_add_custom_cb(tp_handle_t tp_handle, uint32_t press_sec, tp_cb cb, void  *arg);

/**
  * @brief get the number of a touchpad
  *
  * @param tp_handle Touch pad handle.
  *
  * @return touchpad number
  */
touch_pad_t iot_tp_num_get(tp_handle_t tp_handle);

/**
  * @brief Set the trigger threshold of touchpad.
  *
  * @param tp_handle Touch pad handle.
  * @param threshold Should be less than the max change rate of touch.
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_set_threshold(tp_handle_t tp_handle, float threshold);

/**
  * @brief Get the trigger threshold of touchpad.
  *
  * @param tp_handle Touch pad handle.
  * @param threshold value
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_get_threshold(const tp_handle_t tp_handle, float *threshold);

/**
  * @brief Get the IIR filter interval of touch sensor when touching.
  *
  * @param tp_handle Touch pad handle.
  * @param filter_ms
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_get_touch_filter_interval(const tp_handle_t tp_handle, uint32_t *filter_ms);

/**
  * @brief Get the IIR filter interval of touch sensor when idle.
  *
  * @param tp_handle Touch pad handle.
  * @param filter_ms
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_get_idle_filter_interval(const tp_handle_t tp_handle, uint32_t *filter_ms);

/**
  * @brief Get filtered touch sensor counter value from IIR filter process.
  *
  * @param tp_handle Touch pad handle.
  * @param touch_value_ptr pointer to the value read
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t iot_tp_read(tp_handle_t tp_handle, uint16_t *touch_value_ptr);

/**
  * @brief Get raw touch sensor counter value from IIR filter process.
  *
  * @param tp_handle Touch pad handle.
  * @param touch_value_ptr pointer to the value read
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_handle is NULL
  */
esp_err_t tp_read_raw(const tp_handle_t tp_handle, uint16_t *touch_value_ptr);

/**
  * @brief Create touchpad slide device.
  *
  * @param num number of touchpads the slide uses
  * @param tps the array of touchpad num
  * @param pos_range Set the range of the slide position. (0 ~ 255)
  * @param p_sensitivity Data list, the list stores the max change rate of the reading value when a touch event occurs.
  *         i.e., (non-trigger value - trigger value) / non-trigger value.
  *         Decreasing this threshold appropriately gives higher sensitivity.
  *         If the value is less than 0.1 (10%), leave at least 4 decimal places.
  *
  * @return
  *     NULL: error of input parameter
  *     tp_slide_handle_t: slide handle
  */
tp_slide_handle_t iot_tp_slide_create(uint8_t num, const touch_pad_t *tps, uint8_t pos_range, const float *p_sensitivity);

/**
  * @brief Get relative position of touch.
  *
  * @param tp_slide_handle
  *
  * @return relative position of your touch on slide. The range is 0 ~  pos_range.
  */
uint8_t iot_tp_slide_position(tp_slide_handle_t tp_slide_handle);

/**
  * @brief delete touchpad slide device
  *
  * @param tp_slide_handle
  *
  * @return
  *     - ESP_OK: succeed
  *     - ESP_FAIL: the param tp_slide_handle is NULL
  */
esp_err_t iot_tp_slide_delete(tp_slide_handle_t tp_slide_handle);

#ifdef __cplusplus
}
#endif

typedef struct {
  float pos_scale;
  float pos_range;
  uint8_t tp_num;
  uint32_t slide_pos;
  float *calc_val;
  tp_handle_t *tp_handles;
} tp_slide_t;
#endif
