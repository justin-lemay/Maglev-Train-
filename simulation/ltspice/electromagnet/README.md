# Electromagnet LTspice simulation

- [Draft2.asc](Draft2.asc) — original electromagnet switching-circuit schematic, with MOSFET, RL coil approximation, flyback diode and pulsed gate input.

The schematic is copied unchanged from the Electromagnet project folder. It references the third-party Microchip model `TC4427_Rev1_SPICE_Nodel.MOD`. The manufacturer model is not redistributed here; restore the original model from the local project folder (or obtain it from Microchip) alongside the schematic before running it.

Raw waveform data, logs and database files are excluded. Selected exported plots and the average-current measurement are included below. The simulation has not been rerun or independently validated after import.

## Transient simulation results

These plots document a later simulation run with a 0–5 V PWM signal at approximately 20 kHz (50 µs period) and 10% duty cycle (5 µs on-time). The current is the simulated inductor current, `I(L1)`. The archived `Draft2.asc` uses an earlier pulse and transient configuration and is retained unchanged; it does not reproduce these plots as archived.

| Quantity | Simulated result |
| --- | ---: |
| PWM frequency | 20 kHz |
| Duty cycle | 10% |
| Average coil current (25–80 ms) | 280.26 mA |
| Approximate peak coil current | 284 mA |
| Approximate minimum coil current | 276.5 mA |
| Approximate peak-to-peak current ripple | 7.5 mA |
| Relative peak-to-peak ripple | 2.7% |

The average current is taken from the LTspice measurement output; the ripple and extrema are estimated from the plotted waveform. These are simulation results, not physical prototype measurements.

### Startup transient (0–100 ms)

![Simulated coil current and PWM signal over the 100 ms startup transient](results/coil-current-transient.png)

Coil current rises from zero and approaches a periodic steady state near 280 mA.

### PWM startup detail (0–600 µs)

![Coil current buildup over individual PWM cycles during startup](results/pwm-startup-detail.png)

The zoomed startup response shows the current increasing during successive PWM on-times and decreasing between pulses.

### Steady-state current ripple (approximately 38.7–39.1 ms)

![Steady-state coil current ripple and PWM signal](results/steady-state-current-ripple.png)

The current remains approximately between 276.5 and 284 mA across successive cycles.

### Average current measurement

![LTspice average inductor current measurement from 25 to 80 ms](results/average-current-measurement.png)

The exported measurement reports 0.280255753439 A averaged from 25 to 80 ms.
