/**
 * @file     main.cpp
 * @brief    main application for button/LED interaction system
 * @author   Martin Cvitic
 * @date     2025-05-10
 * @version  1.0
 *
 * @details  Implements main application logic for:
 *           - Zbus message passing between components
 *           - LED output control
 *           - Button input with debouncing
 * 
 * @copyright (c) 2025 Martin Cvitic
 * SPDX-License-Identifier: Apache-2.0
 */

#include "button.h"
#include "led.h"
#include <zephyr/kernel.h>
#include <zephyr/logging/log.h>

#define LED_NODE        DT_ALIAS(led1)
#define BUTTON_NODE     DT_ALIAS(sw0)

LOG_MODULE_REGISTER(main, LOG_LEVEL_INF);

#if !DT_NODE_HAS_STATUS_OKAY(BUTTON_NODE)
#error "Unsupported board: button devicetree alias is not defined"
#endif

#if !DT_NODE_HAS_STATUS_OKAY(LED_NODE)
#error "Unsupported board: LED devicetree alias is not defined"
#endif

static const struct gpio_dt_spec buttonInstance = GPIO_DT_SPEC_GET(BUTTON_NODE, gpios);
static const struct gpio_dt_spec ledInstance = GPIO_DT_SPEC_GET(LED_NODE, gpios);

int main(void)
{
    Button button(buttonInstance);
    LED led(ledInstance);

    if (button.init() != 0 || led.init() != 0)
    {
        LOG_ERR("Initialization failed.");
        return -ENODEV;
    }

    LOG_INF("Main application started: Press BUTTON 1.\n");

    while (true)
    {
        k_sleep(K_SECONDS(1));
    }

    return 0;
}