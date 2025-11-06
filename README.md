# ESP32-C3 Super Mini Pinout

This document provides the pin mapping and functions of the **ESP32-C3 Super Mini** development board.

### Board datasheet

For more information about the board, you can check the link below:

[ESP32-C3 Super Mini Datasheet (PDF)](https://dl.artronshop.co.th/ESP32-C3%20SuperMini%20datasheet.pdf)



## Pinout Diagram

![ESP32-C3 Super Mini Pinout](ESP32-C3-Super-Mini-Pinout-f.webp)

## Pin Descriptions

The following table describes the pin mapping and its functions.

| Pin     | Function                                                                                           |
|----------|----------------------------------------------------------------------------------------------------|
| **3V3**  | 3.3V output/input (outputs 3.3V from the onboard regulator, or input for external 3.3V supply)     |
| **5V**   | 5V input/output (connects to the USB-C 5V or external 5V supply)                                  |
| **GND**  | Ground pin                                                                                        |
| **GPIO 0** | General-purpose I/O, ADC1, PWM                                                                  |
| **GPIO 1** | General-purpose I/O, ADC1, PWM                                                                  |
| **GPIO 2** | General-purpose I/O, ADC1, Strapping Pin (Boot Mode) *(avoid for general use)*                  |
| **GPIO 3** | General-purpose I/O, PWM                                                                        |
| **GPIO 4** | General-purpose I/O, PWM, default SPI **SCK** pin                                               |
| **GPIO 5** | General-purpose I/O, PWM, default SPI **MISO** pin                                              |
| **GPIO 6** | General-purpose I/O, PWM, default SPI **MOSI** pin                                              |
| **GPIO 7** | General-purpose I/O, PWM, default SPI **SS** pin                                                |
| **GPIO 8** | Onboard LED (active low), Strapping Pin *(avoid for general use)*, default I2C **SDA** pin      |
| **GPIO 9** | Connected to **BOOT** Button (LOW to enter bootloader), Strapping Pin *(avoid for general use)*, default I2C **SCL** pin |
| **GPIO 10** | General-purpose I/O, PWM                                                                       |
| **GPIO 20** | General-purpose I/O, PWM, default UART **RX** pin                                              |
| **GPIO 21** | General-purpose I/O, PWM, default UART **TX** pin                                              |

---

### Strapping Pins

- **GPIO 2**: a strapping to enter bootloader mode – avoid for general use.
- **GPIO 8**: connected to the onboard blue LED (inverted logic/active LOW); it’s also a strapping pin;
- **GPIO 9**: connected to the BOOT button – avoid for general use;

You can still use the strapping pins in your projects, however, you need to take into account the fluctuation of the state of these GPIOs when the ESP32 resets or enters into bootloader mode.

---

### Power Pins

When it comes to power pins, you have one 5V, one 3V3, and a GND pin.

The 3V3 pin provides 3.3V from the onboard regulator or accepts 3.3V from an external power source. Similarly, the 5V pin, can be used for input to power the board, or it outputs 5V from the USB power supply.

---

### PWM

All general-purpose GPIOs can output PWM signals.

---

### Analog (ADC) Pins

GPIOs 0, 1, 2, 3, 4, and 5 support analog reading:

- **GPIO 0**: ADC1_CH0
- **GPIO 1**: ADC1_CH1
- **GPIO 2**: ADC1_CH2
- **GPIO 3**: ADC1_CH3
- **GPIO 4**: ADC1_CH4
- **GPIO 5**: ADC1_CH5

---

### UART, I2C, and PWM

Due to the ESP32 multiplexing feature, the UART, SPI, and I2C interfaces can be assigned to nearly any GPIO.

However, when using Arduino IDE, and assuming you’re selecting the ESP32 C3 board in the Boards menu, it will assume the following pins as defaults:

- **UART**: defaults to GPIO 20 (RX) and GPIO21 (TX)
- **SPI**: defaults to GPIO6 (MISO), GPIO7 (MOSI), GPIO10 (SCK), and GPIO 5 (SS)
- **I2C**: defaults to GPIO 8 (SDA) and GPIO 9 (SCL)

--- 

#### Notes
- Avoid using **GPIO 2**, **GPIO 8**, and **GPIO 9** for general I/O, as they are used for boot and configuration functions.
- The onboard LED is connected to **GPIO 8** (active low).
