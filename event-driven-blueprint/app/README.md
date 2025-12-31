# Blueprint for creating event-driven C++ Zephyr applications supported by zbus

![Zephyr RTOS](https://img.shields.io/badge/Zephyr-RTOS-blue)

## Overview

This project contains is a modified version of [Zephyr's Example Application](https://github.com/zephyrproject-rtos/example-application?tab=readme-ov-file#zephyr-example-application) that serves as a sensible starting point for developing event-driven C++ applications supported by zbus.
Therefore, it's core logic aims to be minimal as possible with the most basic user interface enabled: buttons and LEDs.

This project's application simlpy blinks an LED twice on button release and prints the state of the button to the console.

*NOTE#1: Since this application is based on the [Zephyr's Example Application](https://github.com/zephyrproject-rtos/example-application?tab=readme-ov-file#zephyr-example-application), it is a type of a [workspace application](https://docs.zephyrproject.org/latest/develop/application/index.html#zephyr-workspace-application) that you need to obtain to get started with this project as well as follow the [Getting Started Guide](https://docs.zephyrproject.org/latest/develop/getting_started/index.html) if you haven't already.*

*NOTE#2: I have cloned the example application inside the `zephyrproject` directory and started working from there. This repository contains only the modified folders and files in respect to Zephyr's `example-application` repository.*

*NOTE#3: default version of C++ in Zephyr is C++11, so be mindful when working with smart pointers in Zephyr.*

For demonstration purposes, I will use `nrf52dk/nrf52832` as the target board but this project will work out-of-the-box with any board supported by Zephyr with slight adjustments to the device tree (i.e. modifications to the overlay file in `boards` directory) and possibly the flashing commands as described in Building and Flashing section of the `README.md`.

A simple demonstration on [nrf52DK](https://www.nordicsemi.com/Products/Development-hardware/nRF52-DK) can be seen here:
![Button-LED Demo](../images/demo.gif "Demo of button press triggering LED blink")

This application uses Zephyr's [zbus](https://docs.zephyrproject.org/latest/services/zbus/index.html) to enable interthread communcation between threads responsible for handling the button and LED repectively.
A button press is registered in an interrupt service routine inside of which a [workqueue thread](https://docs.zephyrproject.org/latest/kernel/services/threads/workqueue.html) is registered which then publishes the button state to zbus.
An observer (i.e. `led_observer`) of the channel of interest (i.e. `button_chan` cahnnel) reacts to button being pressed in it's callback function by spawning a thread in which the LED is then blinked twice.

## Building and Flashing

To build the appplication, source the environment of the shell you will be working in and inside the `app` directory run the `west build` command:

```
python3 -m venv ~/zephyrproject/.venv
source ~/zephyrproject/.venv/bin/activate
cd app
west build -p always -b nrf52dk/nrf52832
```
To flash the device, run the following:
```
west flash
```
If you are experiencing flashing issues, see more info on flashing [here](https://docs.zephyrproject.org/latest/develop/west/build-flash-debug.html#flashing-west-flash).

For nRF52DK debug UART pins are exposed on P0.11 and P0.12 as documented [here](https://docs.zephyrproject.org/latest/boards/nordic/nrf52dk/doc/index.html).
Then in a seprate terminal, open a serial port and observe the console messages if needed. In my case, I ran:
```
picocom -b 115200 /dev/ttyACM0
```
and observed the output:
```
*** Booting Zephyr OS build v4.3.0-2729-g458e6f8ae3df ***
[00:00:00.398,590] <inf> main: Main application started: Press BUTTON 1.

[00:00:48.879,730] <inf> button: Button PRESSED
[00:00:49.033,966] <inf> button: Button RELEASED
[00:00:50.002,532] <inf> button: Button PRESSED
[00:00:52.521,697] <inf> button: Button RELEASED
```