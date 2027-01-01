# Specification

>    ⢠⠋⠉⠑⠤⣄⠀⠀⠀⠀⠀⠀⠀⣠⠤⠊⠉⠙⡄  
>    ⣫⠀⣺⢳⣦⠀⡹⠀⠀⠀⠀⠀⢏⠀⣴⢾⣓⠀⢜  
>    ⢱⠄⢨⡷⠜⠋⠀⠀⠀⠀⠀⠀⠀⠙⠫⢶⡇⠀⡎  
>     ⠈⠛⠉⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠉⠛⠀  

## Hardware

```txt
        へ ♡
    ૮ > <)
    / ⁻ ៸|
 乀(ˍ,ل ل
```

- **NUCLEO-F756ZG** development board.
- **12V Pololu #4752 DC motor**, with a 30:1 gearbox, rated at 330 RPM and 5.5A stall current,
    built in CPR 64 encoder (64 pulses per rotation)
- **ACS712** current sensor, ±20A range, 5V supply.
- **MDD10A** 10A / 30V dual-channel H-bridge (PWM + DIR).
- **HW-040** incremental encoder.
- **SPI TFT modules:**
    - ILI9341, 240×320.
    - ILI9488, 320×480.
    - Both modules include an SPI SD card slot.
- Standard push buttons.

## Goals to Accomplish 

```txt
  /\____/\
> •     •  <
```

### Minimum Requirements (25%) ⦮ ⦯ ⟆

- [ ] Constant sampling period.
- [ ] Ability to specify a setpoint within the system's safe operating range.
- [ ] Steady-state error within **5% of the system's operating range**.
- [ ] Ability to configure the setpoint over serial communication.
- [ ] Ability to monitor and retrieve the following signals over serial communication or a dedicated
    I/O device:
    - Measured value.
    - Reference value (setpoint).
    - Control signal.

### Additional Features (75%) ≽^•⩊•^≼

- [ ] CRC-based error detection for serial communication on both PC and MCU sides.
- [ ] Integration of **FreeRTOS**, utilizing features such as tasks, queues, and software timers.
- [ ] RTC timestamping with time synchronization over **SNTP/NTP**.
- [ ] SD card integration with a filesystem for storing measurement logs and configuration
    parameters.
- [ ] Dedicated desktop application written in **C++** for graphical configuration and real-time
    signal visualization.
- [ ] Network communication using **LwIP and Ethernet (TCP/UDP)** to communicate with the desktop
    application.

## Specification

>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  
>⠀⠀⠀⣠⣤⡀⣾⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  
>⠀⠀⣀⡻⡿⢂⣛⡋⣺⣿⠂⠀⠀⠀⠀⠀⠀⠀⠀  
>⠀⠀⣿⡿⣰⣿⣿⣿⣦⡀⠀⠀⠀⠀⠀⠀⠀⠀⠀  
>⠀⠀⠀⠀⢺⣿⡿⠻⠟⠃⠀⠀⣠⡀⠀⠀⠀⠀⠀  
>⠀⠀⠀⠀⠀⠀⠀⠀⠀⣰⣶⡸⣿⡟⣰⣾⡆⠀⠀  
>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⣫⣶⣶⣦⡘⢛⣠⡀⠀  
>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⣿⣿⣿⣿⣿⠺⠿⠃⠀  
>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠈⠛⠋⠀⠀⠀⠀  
>⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀⠀  

### Controlled System ᯠ˶   ᯄ

- The controlled variable is the **rotation speed of a 12V DC motor**, in the range of 0–330 RPM
    (0–100% of the nominal speed). The motor has a 30:1 gearbox.
- The possible inputs to the regulator are:
    - **Incremental encoder signals** (phase-shifted pulses).
    - **Analog current sensor voltage** (0–5V, requiring conditioning for the MCU's 3.3V ADC; 2.5V
        zero-current midpoint, ±20A range, 100mV/A sensitivity).
- The system's control output is a **PWM signal**, with a frequency between 1Hz to 10kHz.
- The regulator algorithm may use a **PID or cascade PID** architecture, with selectable
    anti-windup implementations and an independent sampling period (in multiples of the base timer
    period of 100µs).

### Acquisition >^. .^<

- Inputs can be acquired using:
    - Hardware timers for encoder pulse acquisition.
    - ADC (12-bit, 3.3V reference) for analog signals.
- Signal filtering should be implemented **only if necessary** and should be configurable.
- Sampling frequency should be in the range of **1–10kHz** (same as regulator).
- Sampling jitter should not exceed **10µs** (initial target). It is measured as the deviation in
    time between consecutive sampling sequence start times.

### Control Loop 𑄝੭

```mermaid
flowchart TB
    TIM["Base timer (100 µs)"]
    ISR["Timer ISR"]
    ADC["ADC / Encoder acquisition"]
    MEAS["Measurement storage"]
    NOTIFY["Task notification"]
    REG["Regulator task (CMSIS-DSP)"]
    SP["Setpoint"]
    ERR["Error calculation"]
    OUT["PWM update"]
    COMM["Communication task"]

    TIM --> ISR
    ISR --> ADC
    ISR --> NOTIFY
    ADC --> MEAS
    NOTIFY --> REG
    MEAS --> ERR
    SP --> ERR
    ERR --> REG
    REG --> OUT
    COMM -->|"Atomic update"| SP
```

The timer ISR should have one of the highest interrupt priorities **permitted by the FreeRTOS API**.
The regulator task should have a suitably high RTOS task priority to ensure timely execution.

### Configuration and Telemetry ⪩ ⪨ ꠹ ᩚ

- If possible, serial communication should use the MCU's **hardware CRC peripheral**. Otherwise, CRC
    should be calculated programmatically.
- The only parameter that can be modified while the regulator is running is the **setpoint**. All
    other parameters can only be modified after the regulator has been stopped and the base timer
    has been disabled.
- Configuration can be provided through two interfaces:
    - **Human-readable command interface**, e.g. `PARAM SET Kp 2.5;`, `SP 100`.
    - **High-speed binary application interface**, composable from code through a C ABI.
- Measurements are stored in two places:
    - **RAM:** using a double-buffered array of measurement descriptors, with RTC timestamps
        extended to 100µs resolution using the ISR's generating timer.
    - **SD card:** as user-accessible logs in `.csv` format.
- Measurements are transmitted only through the high-speed application interface:
    - After a buffer has been filled, or
    - After a predefined time interval (e.g. 100ms).
- If the application fails to acknowledge a received packet a predefined number of times (e.g. 5),
    the connection is considered lost. No further packets are transmitted until a new handshake is
    received.
- If any logging operation fails, a warning should be sent to the user, accompanied by an
    appropriate error or overflow counter. Logging should be aborted in favour of retaining the most
    recent measurements. Logging is considered a **best-effort operation**.
- Logging, telemetry, and configuration tasks must **never block or delay the regulator loop**. They
    should operate independently of the real-time control path.

#### Binary Protocol ₍^.  ̫.^₎⟆ ‍

*Proposed packet descriptor:*

```c
typedef struct {
    uint8_t sequence_nr;
    uint8_t cmd;
    uint16_t size;
    uint16_t crc;
    const uint8_t *data;  // Payload pointer; size is measured in bytes.
} ComPacket_t;
```

*Example transmission layout:*

```txt
| 00001000 | 00001000  | 00000000 00000100 | CRC16 | BYTE      | FLOAT |
| Seq. nr 8| PARAM SET | SIZE 4            | CRC   | Kp        | 2.0   |
```

## System Reusability 

```txt
 /\___/\
꒰ ˶• ༝ - ˶꒱
./づᡕᠵ᠊ᡃ࡚ࠢ࠘ ⸝່ࠡࠣ᠊߯᠆ࠣ࠘ᡁࠣ࠘᠊᠊°.~♡︎
```

- The regulator software should primarily be written as **purpose-built software**, until all the
    requirements have been met.
- This does not excuse code that cannot be easily extended with additional configuration
    functionality.
- There is no need to abstract away multiple unused types of inputs. However, the components that
    are implemented should be designed with **reasonable extensibility** in mind, including the
    possibility of runtime probing and configuration where appropriate.