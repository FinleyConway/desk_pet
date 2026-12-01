# desk_pet

A desk pet that plays small videos for a Christmas present

## How to use example

Using a [ESP32-S3-Touch-LCD-1.54 device designed by Waveshare](https://docs.waveshare.com/ESP32-S3-Touch-LCD-1.54) which features wifi, bluetooth, LCD touch screen with a 6-axis accelerometer, gyroscope sensors. 

<p align="center">
<img width="400" height="300" alt="image" src="https://github.com/user-attachments/assets/5b20daec-34e9-4f07-8f96-a0894f327227" />
</p>

Follow the official guide to setup esp-idf project:
- [ESP32 Getting Started Guide](https://docs.espressif.com/projects/esp-idf/en/stable/get-started/index.html)

## Build and Flashing

- Make sure device is connected to computer via usb-c
- Make sure to enable PSRAM to allow to copy large video files into ram for playing
- Run `idf.py build flash` to build and flash project to the device
- Run `idf.py monitor` to monitor debug logs created from the device
