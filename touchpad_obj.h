#include "driver/touch_pad.h"
#include "touchpad.h"
/**
 * class of touchpad slide
 */
class CTouchPadSlide
{
private:
    tp_slide_handle_t m_tp_slide_handle;

    /**
     * prevent copy construct
     */
    CTouchPadSlide(const CTouchPadSlide &);
    CTouchPadSlide &operator=(const CTouchPadSlide &);

public:
    /**
     * @brief constructor of CTouchPadSlide
     *
     * @param num number of touchpads the slide uses
     * @param tps the array of touchpad num
     * @param pos_range the position range of each pad, Must be a multiple of (num-1).
     * @param p_sensitivity  Data list(x list + y list), the list stores change rate of the reading
     *         value when a touch event occurs. i.e., (non-trigger value - trigger value) / non-trigger value.
     *         Decreasing this threshold appropriately gives higher sensitivity.
     *         If the value is less than 0.1 (10%), leave at least 4 decimal places.
     */
    CTouchPadSlide(uint8_t num, const touch_pad_t *tps, uint32_t pos_range = 50, const float *p_sensitivity = NULL);

    ~CTouchPadSlide();

    /**
     * @brief Get relative position of touch.
     *
     * @return relative position of touch on slide. The range is 0 ~  pos_range.
     */
    uint8_t get_position();

    void log_raw_value();
    void log_filtered_value();
};