# I2C Encoder

An I2C addressable rotary encoder

![](./doc/encoder.jpg)

## Abstract

This is an I2C peripheral based on a CH32V003 low-cost RISC-V MCU that will report rotary encoder motion to the I2C controller. It supports any EN11 type mechanical switch type encoder including those with push-button shafts. It also includes an RGB LED with PWM brightness control. Solder-blob type address selection jumpers are included that allow up to eight encoders on a single bus. JST 4-pin QWIIC connectors are provided that enable daisy-chaining devices.

## Hardware

A Kicad design with schematic and layout is provided in the [Hardware](Hardware) directory.

## Firmware

 CH32V003 firmware for the project is based on cnlohr's [ch32fun](https://github.com/cnlohr/ch32fun) and source is found in the [Firmware](Firmware) directory.

## Testing

This project provides only an I2C peripheral. To use it you'll need an I2C controller to fetch the encoder data and update the RGB brightness values. I have a simple demonstration of this using the [ch32v003_lcd_nav](https://github.com/emeb/ch32v003_lcd_nav) board. Find that firmware here: [nl_i2ctst](https://github.com/emeb/ch32v003_lcd_nav/tree/main/firmware/nl_i2ctst) 

## Usage

By default the I2C peripheral is accessible at address 0x4X where is is 0-7 depending on the state of the solder jumpers A2:A0 on the back of the board. An open jumper (no solder) represents a logical '1' and soldered indicates a '0', so with no solder you'll find the device at address 0x47 and when all are soldered it will appear at address 0x40. 

Communication with the device takes place using ordinary I2C protocol of at least three bytes where byte 1 is the standard 7-bit device address and R/W flag, byte 2 is the 8-bit register address within the device and byte 3 is the read or write data Longer transactions are possible where any additional bytes are further reads / writes of subsequent registers with autoincrement from the initial register address provided in byte 2.

The register mapping is as follows:

| Address | Name    | Function                                                                                                          |
| ------- | ------- | ----------------------------------------------------------------------------------------------------------------- |
| 0       | Red     | Red LED value (0-255)                                                                                             |
| 1       | Green   | Green LED value (0-255)                                                                                           |
| 2       | Blue    | Blue LED value (0-255)                                                                                            |
| 3       | Button  | Button result (bit 0 = current state, bit 1 = rising edge since last read, bit 2 = falling edge since last read)  |
| 4       | Encoder | Encoder clicks since last read (-128 - 127)                                                                       |
| 5       | Type    | Encoder control<br/>    bits 1:0 = type : 0=full step, 1= half step, 2 = quarter step<br/>    bit 2 = 0=CW, 1=CCW |


