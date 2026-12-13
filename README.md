# I2C Encoder

An I2C addressable rotary encoder

![](./doc/encoder.jpg)

## Abstract

This is an I2C peripheral based on a CH32V003 low-cost RISC-V MCU that will report rotary encoder motion to the I2C controller. It supports any EN11 type mechanical switch type encoder including those with push-button shafts. It also includes an RGB LED with PWM brightness control. Solder-blob type address selection jumpers are included that allow up to eight encoders on a single bus. JST 4-pin QWIIC connectors are provided that enable daisy-chaining devices.

## Hardware

A Kicad design with schematic and layout is provided in the [Hardware](Hardware) directory.

## Firmware

 CH32V003 firmware for the project is based on cnlohr's [ch32fun](https://github.com/cnlohr/ch32fun) and source is found in the [Firmware](Firmware) directory.


