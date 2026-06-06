# MSP432 Joystick Tone Generator

An embedded systems project that turns the joystick on the Educational BoosterPack MKII into a real-time tone controller. The application runs on a TI MSP432P401R LaunchPad, reads analog joystick input through the ADC, maps joystick direction to musical frequencies, and drives the on-board buzzer with PWM.

## Demo

![MSP432 joystick tone generator demo](./assets/demo.gif)

Full-quality demo video: [IMG_3616.MOV](./IMG_3616.MOV)

## Project Overview

This project demonstrates direct hardware control on an ARM Cortex-M4 microcontroller. The firmware continuously samples the joystick X/Y position, classifies the joystick direction into one of eight regions, and updates the Timer A PWM period to output a corresponding buzzer tone. When the joystick is centered, the buzzer is silenced.

The implementation focuses on:

- ADC-based analog joystick input
- PWM tone generation using Timer A0
- Register-level MSP432 peripheral configuration
- Real-time polling and responsive hardware output
- Board support abstraction for BoosterPack peripherals

## Hardware Used

- Texas Instruments MSP432P401R LaunchPad
- BOOSTXL-EDUMKII Educational BoosterPack MKII
- BoosterPack analog joystick
- BoosterPack buzzer connected to `P2.7 / TA0.4 / J4.40`

## How It Works

`main.c` initializes the joystick and buzzer, then continuously reads the joystick position as 10-bit ADC values from `0` to `1023`.

The joystick range is divided into a 3 by 3 grid:

- Center region: buzzer off
- Eight outer regions: play a different tone

The buzzer frequency is changed by updating `TA0CCR0`, which changes the PWM period. A 50% duty cycle is used for audible output.

## Tone Mapping

| Joystick position | Frequency |
| --- | ---: |
| Top right | 1760 Hz |
| Top center | 1661 Hz |
| Top left | 1480 Hz |
| Right | 1319 Hz |
| Left | 1175 Hz |
| Bottom right | 1109 Hz |
| Bottom center | 988 Hz |
| Bottom left | 880 Hz |
| Center | Off |

## Technical Highlights

- Configured MSP432 ADC inputs for joystick X/Y readings.
- Used Timer A0 PWM output to generate buzzer tones.
- Mapped analog input thresholds to discrete control regions.
- Disabled the watchdog timer during startup for predictable lab execution.
- Built with a Keil uVision project targeting the `MSP432P401R` Cortex-M4.

## Repository Structure

```text
.
├── README.md
├── IMG_3616.MOV
├── assets/
│   └── demo.gif
└── msp432-joystick-tone-generator/
    ├── main.c                 # Application logic and joystick-to-tone mapping
    ├── BSP.c / BSP.h          # BoosterPack board support package
    ├── ClockSystem.c / .h     # MSP432 clock configuration helpers
    ├── CortexM.c / .h         # Cortex-M helper functions
    ├── msp432p401r.h          # MSP432 register definitions
    ├── lab_6.uvprojx          # Keil uVision project file
    ├── lab_6.uvoptx           # Keil uVision project options
    └── RTE/                   # Keil runtime environment files
```

## Build and Run

1. Open `msp432-joystick-tone-generator/lab_6.uvprojx` in Keil uVision.
2. Select the `Target 1` build target.
3. Build the project.
4. Connect the MSP432P401R LaunchPad with the Educational BoosterPack MKII attached.
5. Flash the firmware to the board.
6. Move the joystick to play different tones. Return it to the center to stop the buzzer.

## Skills Demonstrated

- Embedded C programming
- ARM Cortex-M microcontroller development
- ADC peripheral usage
- Timer/PWM configuration
- Hardware abstraction through a board support package
- Debugging and validating behavior on physical hardware

## Future Improvements

- Add button-controlled octave or scale selection.
- Add debounced joystick select input for mode switching.
- Display the active note or frequency on the BoosterPack LCD.
- Refactor the frequency map into a configurable lookup table.
