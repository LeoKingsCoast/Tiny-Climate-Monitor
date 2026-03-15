# Tiny Climate Monitor

This simple project uses the Attiny202 microcontroller to control DHT11 Temperature and Humidity sensor, and display the acquired information on a 16x2 LCD Display.

The final program, compiled with level 1 optimization, occupies about 1.8kB of program memory, leaving some margin from the 2kB limit of the Attiny202.

![demonstration](assets/demonstration.jpg)

## Dependencies

Software dependencies:

- AVR Compilation Toolchain

Hardware dependencies:

- 1x Attiny202 Microcontroller
- 1x DHT11 Sensor
- 1x 16x2 LCD Display
- 1x JTAGv2 to UPDI bridge (to program the microcontroller)
- 5V Power Source

## Run the Project

Before building and running, you must assemble the circuit. Refer to the [schematic diagram](#schematic) to assemble the project.

You will also need a JTAGv2 to UPDI Bridge to flash the program into the Attiny202. You can [build one using an Arduino](https://github.com/ElTangas/jtag2updi) or use another UPDI programmer. You can obtain a list of the programmers supported by AVRDUDE by running `avrdude -c ?`. Alternatively, refer to the [AVRDUDE Documentation](https://avrdudes.github.io/avrdude/) for supported programmers.

To build the project, follow the instructions below:

1. Install build-time dependencies:

    ```bash
    sudo pacman -S 
    ```

1. Clone and build the project:

    ```bash
    make
    ```

1. Connect the Bridge between your computer and the Attiny202. The Brigde should appear on your system as a `/dev/ttyUSB` device.

    ```bash
    ls /dev/ttyUSB*
    # ttyUSB0
    ```

1. Flash the compiled binary into the microcontroller, providing the path to the bridge to `make`:

    ```bash
    make flash TTY=/dev/ttyUSB0
    ```

## Schematic

See below the schematic diagram for the project:

![](assets/schematic.png)

