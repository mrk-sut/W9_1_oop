#include <event.h>
#include <Arduino.h>


lv_chart_series_t*adc_chart_data33;
lv_chart_series_t*adc_chart_data34;

void update_chart_adc_33_34(lv_timer_t*timer)
{
    LV_UNUSED(timer);
    lv_chart_set_next_value(objects.adc_33_34_chart, adc_chart_data33,analogRead(33));
    lv_chart_set_next_value(objects.adc_33_34_chart, adc_chart_data34,analogRead(34));
}

void init_adc_33_34_chart()
{
    int pointcount = 50;
    int min_value = 0;
    int max_value = 4095;
    // Set type of the chart
    lv_chart_set_type(objects.adc_33_34_chart, LV_CHART_TYPE_LINE);
    // Set the number of points on the chart
    lv_chart_set_point_count(objects.adc_33_34_chart, pointcount);
    // Set the range of the Y axis
    lv_chart_set_range(objects.adc_33_34_chart, LV_CHART_AXIS_PRIMARY_Y, min_value, max_value);
    // Create a data series for the chart
    adc_chart_data33 = lv_chart_add_series(objects.adc_33_34_chart, lv_color_hex(0xffff696a), LV_CHART_AXIS_PRIMARY_Y);
    adc_chart_data34 = lv_chart_add_series(objects.adc_33_34_chart, lv_color_hex(0xff69ff94), LV_CHART_AXIS_PRIMARY_Y);
}

void event_handler(lv_event_t*e)
{
    lv_event_code_t code = lv_event_get_code(e);
    lv_obj_t *obj = lv_event_get_target(e);
    int*pLED = (int*)lv_event_get_user_data(e);
    if(obj == objects.onled_bt && code == LV_EVENT_CLICKED){
        gpio_set_level((gpio_num_t)*pLED, 1);
    }
    else if(obj == objects.offled_bt){
        gpio_set_level((gpio_num_t)*pLED, 0);
        
    }
}