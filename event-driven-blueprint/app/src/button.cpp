/**
 * @file     button.cpp
 * @brief    Button input handler implementation
 * @author   Martin Cvitic (martincvitic19@gmail.com)
 * @date     2025-12-29
 * @version  1.0
 *
 * @details  Implements button input handling including:
 *           - GPIO interrupt configuration
 *           - Debounce logic
 *           - Zbus message publishing
 * 
 * @copyright (c) 2025 Martin Cvitic
 * SPDX-License-Identifier: Apache-2.0
 */

#include "button.h"
#include <zephyr/logging/log.h>
#include <zephyr/zbus/zbus.h>

LOG_MODULE_REGISTER(button, LOG_LEVEL_INF);

ZBUS_CHAN_DEFINE
(
    button_chan,
    struct button_msg,
    NULL, NULL,
    ZBUS_OBSERVERS(led_observer),
    ZBUS_MSG_INIT(.pressed = false, .timestamp = 0)
);

struct gpio_callback Button::_button_cb;
struct k_work Button::_work;
int64_t Button::_last_interrupt_time = 0;
bool Button::_last_state = false;
Button* Button::_instance = nullptr;

Button::Button(const struct gpio_dt_spec &button_spec)
    : _button(button_spec) {}

int Button::init()
{
    _instance = this;
    k_work_init(&_work, work_handler);

    if (!gpio_is_ready_dt(&_button))
    {
        LOG_ERR("Button device not ready");
        return -ENODEV;
    }

    int ret = gpio_pin_configure_dt(&_button, GPIO_INPUT | GPIO_PULL_UP);
    if (ret != 0)
    {
        LOG_ERR("Failed to configure button: %d", ret);
        return ret;
    }

    ret = gpio_pin_interrupt_configure_dt(&_button, GPIO_INT_EDGE_BOTH);
    if (ret != 0)
    {
        LOG_ERR("Failed to configure interrupt: %d", ret);
        return ret;
    }

    gpio_init_callback(&_button_cb, isr_handler, BIT(_button.pin));
    gpio_add_callback(_button.port, &_button_cb);

    int val = gpio_pin_get_dt(&_button);
    if (val < 0)
    {
        LOG_ERR("Failed to read initial button state");
        return val;
    }
    _last_state = (val == 0);

    return 0;
}

void Button::isr_handler(const struct device *dev,
                           struct gpio_callback *cb,
                           uint32_t pins)
{
    (void)dev;
    (void)cb;
    (void)pins;

    int64_t now = k_uptime_get();
    if ((now - _last_interrupt_time) > _debounce_ms)
    {
        k_work_submit(&_work);
        _last_interrupt_time = now;
    }
}

void Button::work_handler(struct k_work *work)
{
    (void)work;
    Button *self = _instance;

    int val = gpio_pin_get_dt(&self->_button);
    if (val < 0)
    {
        LOG_ERR("Failed to read button");
        return;
    }

    bool pressed = (val == 0);
    if (pressed == _last_state)
    {
        return;
    }

    _last_state = pressed;

    button_msg msg =
    {
        .pressed = pressed,
        .timestamp = k_uptime_get_32()
    };

    zbus_chan_pub(&button_chan, &msg, K_NO_WAIT);
    LOG_INF("Button %s", pressed ? "RELEASED" : "PRESSED");
}