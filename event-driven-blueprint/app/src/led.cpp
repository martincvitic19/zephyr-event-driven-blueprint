/**
 * @file     react.cpp
 * @brief    LED reaction handler implementation
 * @author   Martin Cvitic
 * @date     2025-05-10
 * @version  1.0
 *
 * @details  Implements LED control logic including:
 *           - Zbus observer callback
 *           - LED blink patterns
 *           - Timed LED states
 * 
 * @copyright (c) 2025 Martin Cvitic
 * SPDX-License-Identifier: Apache-2.0
 */

#include "led.h"
#include "button.h"
#include <zephyr/logging/log.h>

LOG_MODULE_REGISTER(LED, LOG_LEVEL_INF);
ZBUS_LISTENER_DEFINE(led_observer, LED::observer_cb);

struct gpio_dt_spec LED::_led;
struct k_work_delayable LED::_led_work;
uint8_t LED::_blink_remaining = 0;
LED::led_action LED::_current_action = LED::NONE;

LED::LED(const struct gpio_dt_spec &led_spec)
{
    _led = led_spec;
}

int LED::init()
{
    k_work_init_delayable(&_led_work, led_work_handler);

    if (!gpio_is_ready_dt(&_led))
    {
        LOG_ERR("LED device not ready");
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(&_led, GPIO_OUTPUT_INACTIVE);
    if (ret != 0)
    {
        LOG_ERR("Failed to configure LED: %d", ret);
        return ret;
    }

    return 0;
}

void LED::observer_cb(const struct zbus_channel *chan)
{

    const button_msg *msg = static_cast<const button_msg *>(zbus_chan_const_msg(chan));

    k_work_cancel_delayable(&_led_work);

    if (msg->pressed) 
    {
        _current_action = BLINK;
        _blink_remaining = 4;  // 2 blinks
    } 
    else 
    {
        // do nothing
    }

    k_work_reschedule(&_led_work, K_NO_WAIT);
}

void LED::led_work_handler(struct k_work *work)
{
    (void)work;

    switch (_current_action)
    {
    case BLINK:
        if (_blink_remaining > 0)
        {
            gpio_pin_toggle_dt(&_led);
            _blink_remaining--;
            k_work_reschedule(&_led_work, K_MSEC(100));
        }
        else
        {
            gpio_pin_set_dt(&_led, 0);
            _current_action = NONE;
        }
        break;

    case OFF:
        gpio_pin_set_dt(&_led, 0);
        _current_action = NONE;
        break;

    case NONE:
        default:
        break;
    }
}