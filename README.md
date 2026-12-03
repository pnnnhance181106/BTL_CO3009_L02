# CO3009 Traffic Light Controller

This STM32 project controls the traffic lights at a two-way intersection. It runs on a **NUCLEO-F103RB** and uses four push buttons, a 16×2 I²C LCD, and a DHT20 temperature and humidity sensor.

## Operating modes

| Mode | What it does | Controls |
| --- | --- | --- |
| **Automatic** | Alternates green and yellow between the two directions. The other direction stays red. | Press **BTN1** to enter Manual mode. |
| **Manual** | Starts with both directions red. Press BTN2 to give direction 2 a green light, then press it again to request a change. The current direction goes through yellow before the other direction turns green. | **BTN2** requests a change. **BTN1** enters Tuning mode. |
| **Tuning** | Adjusts the red, green, and yellow durations. The LCD shows the values while you edit them. | **BTN2** selects a duration, **BTN3** increases it, and **BTN4** decreases it. Press **BTN1** to apply the changes and return to Automatic mode. |

The controller keeps the red duration equal to the green duration plus the yellow duration for the opposite direction.

## Build the firmware

1. Install [STM32CubeIDE](https://www.st.com/en/development-tools/stm32cubeide.html).
2. Download or clone the project. If you have a ZIP file, extract it first.
3. In STM32CubeIDE, choose **File → Import → General → Existing Projects into Workspace**. Select the project folder containing `.project` and `BTL_CO3009.ioc`, then click **Finish**.
4. Select the **Debug** build configuration and choose **Project → Build Project**.
5. Check that the build completed successfully. The firmware files are generated in the project's `Debug/` folder.

| File | Use |
| --- | --- |
| `Debug/BTL_CO3009.elf` | Run or debug from STM32CubeIDE |
| `Debug/BTL_CO3009.hex` | Flash with STM32CubeProgrammer or load into a compatible Proteus simulation |

If the build succeeds but the HEX file is missing, enable **Convert to Intel Hex file (-O ihex)** under **Project Properties → C/C++ Build → Settings → MCU Post build outputs**, then rebuild.

## Run on the board

1. Connect the traffic-light modules, buttons, LCD, and DHT20 using the pin assignments below and the project circuit diagram.
2. Connect the Nucleo board to your computer through its **ST-LINK USB port** using a data cable.
3. In STM32CubeIDE, select the project and choose **Run As → STM32 C/C++ Application**. For a debug session, choose **Debug As → STM32 C/C++ Application**, then click **Resume** if execution pauses at `main()`.
4. Watch the LEDs. The controller starts with both directions red, then enters the automatic sequence. Press **BTN1** to try Manual and Tuning modes.

If you already have a HEX file, you can flash it with [STM32CubeProgrammer](https://www.st.com/en/development-tools/stm32cubeprog.html). Select **ST-LINK** with the **SWD** interface, connect to the board, open `BTL_CO3009.hex`, and click **Download**. Reset the board after programming if the firmware does not start automatically.

### Pin assignments

| Signal | STM32 pin |
| --- | --- |
| Direction 1 traffic-light module, inputs A and B | PB3 and PB5 |
| Direction 2 traffic-light module, inputs A and B | PB4 and PB10 |
| BTN1, BTN2, BTN3, BTN4 | PA8, PA9, PC7, PB6 |
| I²C1 SCL and SDA for LCD and DHT20 | PB8 and PB9 |

The buttons are active-low. The firmware uses the LCD's 7-bit I²C address `0x21`. If the LEDs run but the LCD stays blank, check the I²C wiring and the address configured in `Core/Inc/lcd.h`.

## Run in Proteus

If you have a Proteus schematic for this project, stop the simulation and open the MCU's properties. Set **Program File** to the freshly built `Debug/BTL_CO3009.hex`. Use a schematic with a compatible **STM32F103RB** model and the pin assignments above, then start the simulation. The STM32F103C6 schematic from the earlier lab uses a different target and pinout.

## Source code

| Path | Purpose |
| --- | --- |
| `Core/Src/main.c` | Initializes peripherals and registers scheduler tasks. |
| `Core/Src/scheduler.c` and `software_timer.c` | Schedule periodic work and track phase durations. TIM2 provides a 10 ms tick, and the main loop runs tasks when they are due. |
| `Core/Src/fsm_automatic.c`, `fsm_manual.c`, and `fsm_tuning.c` | Implement the three operating modes. |
| `Core/Src/traffic_light.c` and `button.c` | Drive the traffic-light outputs and read the buttons. |
| `Core/Src/display.c`, `lcd.c`, and `dht20.c` | Update the display and read temperature and humidity. |
| `BTL_CO3009.ioc` | Stores the pin and peripheral configuration. |

For more details on importing STM32 projects, see the [STM32CubeIDE user guide](https://www.st.com/resource/en/user_manual/um2609-stm32cubeide-user-manual-stmicroelectronics.pdf).
