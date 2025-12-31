/**
 * @file led.h
 * @author Martin Cvitic (martincvitic19@gmail.com)
 * @brief Header file for LED reaction class that handles GPIO and Zbus interactions
 * @version 0.1
 * @date 2025-12-29
 * 
 * @copyright Copyright (c) 2025 Martin Cvitic
 * 
 */

 #pragma once

 #include <zephyr/kernel.h>
 #include <zephyr/zbus/zbus.h>
 #include <zephyr/drivers/gpio.h>
 #include "led.h"
 
 /**
  * @class LED
  * @brief Class for managing LED reactions to button state changes via Zbus
  * 
  * This class handles LED control including blinking patterns and timed on/off states
  * in response to button state changes received through Zbus channels.
  */
 class LED
 {
 public:
     /**
      * @brief Construct a new LED object
      * @param led_spec GPIO device tree specification for the LED
      */
     LED(const struct gpio_dt_spec &led_spec);

     /**
      * @brief Initialize the LED GPIO and work queue
      * @return int 0 on success, negative error code on failure
      */
     int init();
 
     /**
      * @brief Zbus observer callback for button state changes
      * @param chan Pointer to the zbus channel that triggered the callback
      */
     static void observer_cb(const struct zbus_channel *chan);
 
     /**
      * @brief Work queue handler for LED control
      * @param work Pointer to the work structure
      */
     static void led_work_handler(struct k_work *work);
 
 private:
     static struct gpio_dt_spec _led;
     static struct k_work_delayable _led_work;
     static uint8_t _blink_remaining;

     /**
      * @enum led_action
      * @brief Possible LED actions
      */
     static enum led_action
     {
         NONE,
         BLINK,
         OFF
     } _current_action;
 };