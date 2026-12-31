Real-time smart Health Monitoring System (LPC21xx)
Author: Vedhavyas Mabbu
Overview
This project is an embedded real-time health monitoring system built using the ARM7TDMI-based LPC21xx microcontroller. It continuously measures a patient's blood oxygen saturation ($\text{SpO}_2$) and body temperature, timestamps the readings using the internal Real-Time Clock (RTC), logs the data via UART0, and triggers visual alerts (LED) when abnormal oxygen levels are detected.
Features
Blood Oxygen ($\text{SpO}_2$) Monitoring:
Interfaces with a MAX3010x pulse oximeter sensor over I2C to read Red and IR optical data and compute $\text{SpO}_2$ levels using AC/DC component ratios.
Temperature Sensing:
Reads analog voltage from an LM35 temperature sensor via the LPC21xx internal ADC and averages 30 samples for stable temperature readings (in $^\circ\text{C}$).
Real-Time Timestamping:
Utilizes the on-chip RTC to track and format the current time (12-hour AM/PM format) and date.
Serial Telemetry (UART0):
Transmits oxygen levels, temperature, timestamps, and health status alerts over UART0 at 9600 baud.
Alert System:
Categorizes $\text{SpO}_2$ readings into three tiers:
Normal: $\text{SpO}_2 \ge 94.1\%$
Low Oxygen: $90.1\% < \text{SpO}_2 < 94.1\%$
Critical Alert: $\text{SpO}_2 < 90.1\%$ (Triggers an active-low LED alert on P0.17; includes commented support for a buzzer on P0.18).

LCD Driver Support: Includes a 4-bit LCD driver (lcd_driver.c) and a commented-out display routine for showing real-time vitals directly on a 16x2 character LCD.
Hardware Architecture & Pinout
Peripheral / Component
LPC21xx Pins
Protocol / Interface
MAX3010x Sensor
P0.2 (SCL), P0.3 (SDA)
I2C (0xAE write / 0xAF read)
LM35 Temp Sensor
ADC Channel 1
On-chip 10-bit ADC
UART0 (Serial Monitor)
P0.0 (TXD0), P0.1 (RXD0)
UART (9600 bps)
Alert LED
P0.17
GPIO Output (Active Low)
Alert Buzzer (Optional)
P0.18
GPIO Output (Commented out)
16x2 LCD (Optional)
P1.17 – P1.23
4-bit Parallel GPIO

Project Structure
header.h: Central header file containing type definitions, register macros for the MAX3010x sensor, data structures, and function prototypes.
maincode.c: Main application loop managing sensor polling, RTC retrieval, UART logging, and alert threshold checks.
max.c: Low-level driver for initializing, resetting, and reading FIFO samples from the MAX3010x sensor.
spo2.c: Signal processing algorithm that buffers 50 Red/IR samples, calculates AC/DC components, checks finger presence thresholds, and computes $\text{SpO}_2$.
lm35.c: Reads ADC Channel 1 and converts the averaged analog voltage into degrees Celsius.
i2c_driver.c: Bare-metal I2C master driver supporting single-byte and multi-byte buffer reads.
adc_driver.c: Configures PINSEL1 and ADCR for 10-bit analog-to-digital conversion.
uart.c: Initializes UART0 and provides string/integer transmission and reception helpers.
rtc.c: Configures the internal RTC prescalers for a 15 MHz peripheral clock (PCLK) and reads time/date registers.
delay.c: Timer0-based blocking delay functions (delay_sec, delay_ms).
lcd_driver.c: 4-bit character LCD driver supporting strings, integers, and floating-point values.

How the $\text{SpO}_2$ Calculation Works
The system reads 18-bit Red and IR values from the MAX3010x FIFO into a 50-sample circular buffer.
It calculates the DC (average) and AC (mean absolute deviation) values for both signals.
If the IR DC value falls outside the valid finger-detection range (50,000 to 250,000), $\text{SpO}_2$ is marked invalid (0).
Otherwise, it computes the ratio of ratios $R$:

$$R = \frac{\text{Red}_{\text{AC}} / \text{Red}_{\text{DC}}}{\text{IR}_{\text{AC}} / \text{IR}_{\text{DC}}}$$

The final $\text{SpO}_2$ percentage is estimated using the linear approximation:

$$\text{SpO}_2 = 110.0 - 25.0 \times R$$

Values are clamped between 0.0 and 100.0.

Sample UART Output
Every 100 sensor read cycles, the system outputs a formatted log over UART0:

Oxygen level:98
02:30:05 PM 18|12|26
temperature:36.42
Status : NORMAL


Setup & Usage
Open the source files in your ARM7/LPC21xx toolchain (e.g., Keil uVision).
Compile and flash the .hex file onto your LPC21xx development board.
Connect a USB-to-UART converter to P0.0/P0.1 and open a serial terminal at 9600 baud (8N1).
Place a finger steadily on the MAX3010x sensor to begin viewing live $\text{SpO}_2$ and temperature readings.

Notes & Future Improvements
LCD Output: Uncomment the lcd_display() function in maincode.c and call lcd_init() to display readings on the 16x2 LCD.
Buzzer Alert: Uncomment the BUZZER macros in maincode.c to enable audible alerts during critical $\text{SpO}_2$ events.
