# ESP32 Control System

a two board system that uses ESP-NOW to transmit control data from transmitter to receiver. One board takes input from a throttle and a joystick, and the other uses the data to control servos and an esc
## Features

- Roll, pitch, and throttle control
- Two aileron servos, two elevator servos, and one ESC
- Failsafe to center the ailerons if no packets are received

## Hardware

- 2 ESP32 boards
- two-axis analog joystick
- potentiometer for the throttle
- 4 servos
- ESC and motor
- Power for the servos (idealy BEC from the ESC)

### Transmitter wiring
joystick roll-> pin 34
joystick pitch -> pin 35
throttle-> pin 32

### Receiver wiring

right aileron-> pin 14
left aileron-> pin 27
right elevator -> pin 26
left elevator -> pin 25
ESC -> pin 13


## use the mac adress script to get the adress for each ESP, and then enter the correct mac adresses into the coresponding variables in the code.
