# RP2350Touch2.8-WolfSSL
Securing Data in an App on RP235Touch2.8 with WolfSSL. 

Code to go with my YouTube video on my [channel](https://
youtube.com/@drjonea)

## Hardware
Examples are build for the [Waveshare RP2350 Touch 2.8](https://www.waveshare.com/wiki/RP2350-Touch-LCD-2.8) giving me a touch screen for entering PIN numbers on. Built using the Raspberry Pi Pico SDK.

## Examples (exp folder)

### Simple
A example of storing a PIN number in flash and printing a welcome message when that pin number is entered. The PIN number is stored as a st ring in the flash.

### SHA256
Exactly the same user interface and functionality. This time though the PIN is stored as a hash in flash
memory. A SALT is added to generate additional complexity and prevent a simple lookup table attack.

### Hacking
The point of these examples is to show how easy it is to read back the flash and access any data
stored there from a host computer. I use the took picotool. The following command will dump
the non volatile storage area I am using to a file.
```
picotool save -r 0x103ff000 0x10400000 dump.bin
```






