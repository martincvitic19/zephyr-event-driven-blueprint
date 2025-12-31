/**
 * @file button.h
 * @author Martin Cvitic (martincvitic19@gmail.com)
 * @brief Header file for button reading class with interrupt and debounce handling
 * @version 0.1
 * @date 2025-12-29
 * 
 * @copyright Copyright (c) 2025 Martin Cvitic
 * 
 */

 #pragma once

 #include <zephyr/device.h>
 #include <zephyr/drivers/gpio.h>
 #include <zephyr/kernel.h>
 #include <zephyr/sys/util.h>
 #include <cstdint>
 
 /**
  * @struct button_msg
  * @brief Message structure for button state changes
  */
 struct button_msg
 {
     bool pressed;
     uint32_t timestamp;
 };
 
 /**
  * @class Button
  * @brief Class for managing button input with debouncing and interrupt handling
  *
  * This class handles GPIO button input with hardware interrupt triggering,
  * debouncing, and work queue processing for state change events.
  */
 class Button
 {
 public:
     /**
      * @brief Construct a new Button object
      * @param button_spec GPIO device tree specification for the button
      */
     Button(const struct gpio_dt_spec &button_spec);

     /**
      * @brief Initialize the button GPIO and interrupt
      * @return int 0 on success, negative error code on failure
      */
     int init();
 
 private:
    /**
     * @brief Interrupt service routine for button state changes
     * @param dev Pointer to the device structure (unused)
     * @param cb Pointer to the callback structure (unused)
     * @param pins Bitmask of pins that triggered the interrupt (unused)
     */
     static void isr_handler(const struct device *dev,
                           struct gpio_callback *cb,
                           uint32_t pins);
    /**
     * @brief Work queue handler for button state processing
     * @param work Pointer to the work structure (unused)
     */
     static void work_handler(struct k_work *work);
     struct gpio_dt_spec _button;
 
     static struct gpio_callback _button_cb;
     static struct k_work _work;
     static constexpr int64_t _debounce_ms = 50;
     static int64_t _last_interrupt_time;
     static bool _last_state;
     static Button* _instance;
 };