# ESP RainMaker Course Examples

This repository contains the ESP RainMaker examples used in the course "Academia ESP32 Profissional" by Fábio Souza.

The course is available at:
https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

## Examples

| Folder | What it shows |
| --- | --- |
| [rainmaker_basics](rainmaker_basics) | Basic structure of a RainMaker project |
| [gpio_device](gpio_device) | Device with one relay |
| [gpioi_device_2](gpioi_device_2) | Device with two relays |
| [notification](notification) | Push notifications on the phone |

## How To Use

1. Install ESP-IDF. The course uses ESP-IDF 6.1, and the examples also build with 5.5.
2. Clone this repository.
3. Open the folder of one example and run:

```bash
idf.py build
idf.py -p PORT flash monitor
```

Replace `PORT` with the serial port used by your board.

You do not need to clone `esp-rainmaker` or set `RMAKER_PATH`. The components are listed in `main/idf_component.yml` and are downloaded in the first build.

## Adding the Board to the App

1. Install the ESP RainMaker app on your phone (Android or iOS), or update it, and sign in.
2. Open the monitor with `idf.py monitor`. The board shows a QR code.
3. In the app, add a new device and scan the QR code.
4. Choose your Wi-Fi network (2.4 GHz) and type its password.

The ESP32-S2 has no Bluetooth, so the phone connects to the Wi-Fi network created by the board (`PROV_...`) during this step. Accept the connection if the phone asks for it.

If the QR code does not fit in the terminal, open the link shown below it in the monitor.

To start again, run `idf.py erase-flash` and flash the example.

## Using Another Board

The examples are configured for the Franzininho WiFi LAB01 (ESP32-S2). To use another board:

1. **Select the chip.** Run this inside the example folder, using `esp32`, `esp32s3`, `esp32c3` or `esp32c6`:

   ```bash
   idf.py set-target esp32s3
   ```

   This command recreates `sdkconfig`, so select the chip before changing anything in `menuconfig`.

2. **Change the pins.** Run `idf.py menuconfig` and select *Example Configuration*.

3. **Check the flash size.** The examples need at least 4 MB.

Chips with Bluetooth are added to the app through Bluetooth instead of the `PROV_...` network.

## Hardware Reference

- Franzininho WiFi:
https://docs.franzininho.com.br/docs/franzininho-wifi/franzininho-wifi
- Franzininho WiFi LAB01:
https://docs.franzininho.com.br/docs/franzininho-wifi-lab01
