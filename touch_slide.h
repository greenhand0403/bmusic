#ifndef _TOUCH_EVB_
#define _TOUCH_EVB_
#include "freertos/FreeRTOS.h"
#include "freertos/task.h"
#include "freertos/queue.h"
#include <stdio.h>
#include "touchpad.h"


#ifdef __cplusplus
extern QueueHandle_t q_touch;
extern "C"
{
#endif
    void onTouchSlidePos(int pos); // .ino 中定义
    enum
    {
        TOUCH_EVB_MODE_MATRIX,
        TOUCH_EVB_MODE_SLIDE,
        TOUCH_EVB_MODE_SPRING,
        TOUCH_EVB_MODE_CIRCLE,
        TOUCH_EVB_MODE_SEQ_SLIDE,
        TOUCH_EVB_MODE_MAX,
    };

    typedef enum
    {
        TOUCH_EVT_TYPE_SINGLE,
        TOUCH_EVT_TYPE_SINGLE_PUSH,
        TOUCH_EVT_TYPE_SINGLE_RELEASE,
        TOUCH_EVT_TYPE_SPRING_PUSH,
        TOUCH_EVT_TYPE_SPRING_RELEASE,
        TOUCH_EVT_TYPE_MATRIX,
        TOUCH_EVT_TYPE_MATRIX_RELEASE,
        TOUCH_EVT_TYPE_MATRIX_SERIAL,
        TOUCH_EVT_TYPE_SLIDE,
    } touch_evt_type_t;

    typedef struct
    {
        touch_evt_type_t type;
        union
        {
            struct
            {
                int idx;
            } single;
            struct
            {
                int x;
                int y;
            } matrix;
        };
    } touch_evt_t;

    /*
     * Touch slide APIs
     */
    void evb_touch_slide_init_then_run();
    void evb_touch_wheel_init_then_run();
    void evb_touch_seq_slide_init_then_run();
#ifdef __cplusplus
}
#endif
#endif
