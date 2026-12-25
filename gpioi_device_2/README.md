## GPIO Device with Two Relays

**Board:** Franzininho WiFi LAB01 (ESP32-S2)  
**ESP-IDF:** builds with 6.1 and 5.5

### How to use

1. Connect a relay module to GPIO12 and GPIO13. To use other pins, run `idf.py menuconfig` and select *Example Configuration*.
2. Run `idf.py build flash monitor`. The first build needs internet access to download the RainMaker components.
3. Add the board to the ESP RainMaker app with the QR code shown in the monitor.
4. Turn `Relay1` and `Relay2` on and off in the app.

To add the board to the phone app, see [Adding the Board to the App](../README.md#adding-the-board-to-the-app). Using another board? See [Using Another Board](../README.md#using-another-board).

When switching ESP-IDF versions, delete the `build` folder and the `sdkconfig` and `dependencies.lock` files before building. The board settings are restored from `sdkconfig.defaults`.

### Reset

Press and hold the BOOT button, then release it:

- After 3 seconds: erases the Wi-Fi credentials.
- After 10 seconds: restores the factory settings.

### About

This example adds a second relay to the device created in [gpio_device](../gpio_device). The relays are active low: the GPIO goes to 0 when the relay is on.

Schedules and scenes are enabled and can be created in the app.

This code is part of the course "Academia ESP32 Profissional" by Fábio Souza
The course is available on https://cursos.embarcados.com.br/cursos/academia-esp32-profissional/

This example code Creative Commons Attribution 4.0 International License. When using the code, you must keep the above copyright notice, this list of conditions and the following disclaimer in the source code. (http://creativecommons.org/licenses/by/4.0/)

    Author: Fábio Souza
    This code is for teaching purposes only.
    No warranty of any kind is provided.
