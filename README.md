# Magnetic Levitation Train

**Design and development of a scaled, actively controlled electromagnetic suspension (EMS) train.**

A personal electrical engineering project by Justin Lemay. The goal is to develop a scaled maglev vehicle through incremental prototyping, experimental validation, embedded control, custom power electronics, and mechanical design.

**Current milestone: single-point closed-loop levitation achieved.** Development is now moving toward an integrated four-point suspension system and a custom PCB.

[Levitation demonstrations](#single-point-levitation) · [Technical report](testing/electromagnet-characterization/electromagnet-characterization-report.pdf) · [Project documentation](docs/) · [Train CAD](cad/train/)

## Single-point levitation

The bench prototype uses a custom electromagnet, ESP32-based feedback control, optical gap sensing, and PWM-driven power electronics to maintain an air gap against a ferromagnetic target. A linear guide constrains the test platform while the suspension controller regulates vertical motion.

| Physical test stand | Breadboard controller |
| :---: | :---: |
| <img src="media/single-point-levitation/test-stand-prototype.png" alt="Assembled single-point levitation prototype with its linear guide, electromagnet and breadboard controller" width="270"> | <img src="media/electronics/breadboard-controller.jpg" alt="ESP32-based breadboard electromagnet controller" width="270"> |

**Watch the prototype in operation:** [Levitation demo 1](media/single-point-levitation/levitation-demo-01.mov) · [Levitation demo 2](media/single-point-levitation/levitation-demo-02.mov)

The prototype achieved levitation at an approximately 1.6 mm nominal air gap. This is a reported bench milestone; quantitative stability, disturbance-response and repeatability data are still to be documented.

[Prototype documentation and supporting media](testing/single-point-levitation/) · [ESP32 PID firmware](firmware/PID1/PID1.ino) · [Prototype schematic (PDF)](pcb/single-point-levitation/Single_point_levitation.pdf)

## System architecture

The suspension system uses optical feedback to regulate the attractive force of each electromagnet. The single-point prototype validates the fundamental control approach before integrating multiple suspension modules.

```mermaid
flowchart LR
    A["Target air gap"] --> B["ESP32 feedback controller"]
    B --> C["PWM / MOSFET driver"]
    C --> D["Electromagnet"]
    D --> E["Suspension air gap"]
    E --> F["Optical gap sensor"]
    F --> B
    G["DC power supply"] --> C
```

The planned vehicle will use four independently controlled suspension points to regulate vertical position, pitch and roll, with separate lateral guidance. The multi-point controller, integrated PCB and propulsion system are not yet validated.

## Electromagnet design and characterization

<img src="media/electromagnets/coil-prototypes.jpg" alt="Early hand-wound electromagnet prototypes" width="650">

Several custom electromagnet configurations were built and evaluated. The project initially explored repulsive suspension, but experimental testing favored attractive electromagnetic suspension. The design direction was revised based on those results.

### Experimental results

The 70-page Technical Report 001 — Electromagnet Characterization documents the analytical magnetic-force and thermal models, test apparatus, experimental measurements, discussion, and raw data.

| Characterized electromagnet | Measured or documented value |
| --- | ---: |
| Core material | 1018 low-carbon steel |
| Core diameter × length | 9.2 × 15.7 mm |
| Winding | 500 turns of 28 AWG copper wire |
| Room-temperature winding resistance | 5.44 Ω |
| Force-test current range | 0.10–1.00 A |
| Force-test air gaps | 2, 4 and 6 mm |

Key findings:
- Attractive force increased with current and decreased with air gap.
- At 2 mm and 1.0 A, the three recorded total attractive-force magnitudes averaged approximately 443 gf (4.34 N), including permanent-magnet attraction in the characterization setup.
- The 0.75 A and 1.0 A thermal tests reached the 70°C test cutoff; lower-current tests approached lower temperatures. These results do not establish continuous-operation limits.
- The simplified analytical models captured the overall trends, while magnetic-circuit assumptions and measurement uncertainty limited quantitative agreement.

| Force vs. current | Force vs. air gap |
| :---: | :---: |
| <img src="testing/electromagnet-characterization/plots/force-vs-current.png" alt="Measured attractive force versus current at three air gaps" width="450"> | <img src="testing/electromagnet-characterization/plots/force-vs-air-gap.png" alt="Measured attractive force versus air gap at six currents" width="450"> |

<img src="testing/electromagnet-characterization/plots/temperature-vs-time.png" alt="Measured electromagnet temperature over time at four applied currents" width="650">

[All characterization graphs](testing/electromagnet-characterization/#experimental-graphs) · [Read the full characterization report (PDF)](testing/electromagnet-characterization/electromagnet-characterization-report.pdf) · [Experimental and analysis datasets (CSV)](testing/electromagnet-characterization/data/) · [Original experiments and calculations](testing/electromagnet_v1/)

## Mechanical development

Mechanical integration is being developed in SolidWorks. The test-stand designs and physical prototype provide a controlled environment for validating the electromagnet and suspension controller, before transferring the design into the train.

<img src="media/single-point-levitation/test-stand-cad.jpg" alt="CAD section view of the prototype electromagnet assembly" width="270">

### Current train design

The main train CAD model is `train.SLDPRT`. The body, suspension mounts, guideway and integrated electronics packaging are in development.

<img src="media/train-design/train-isometric.png" alt="Isometric view of the current maglev train CAD model" width="720">

| Side view | Front view |
| :---: | :---: |
| <img src="media/train-design/train-side.png" alt="Side view of the current train CAD model" width="420"> | <img src="media/train-design/train-front.png" alt="Front view of the current train CAD model" width="260"> |

[Main SolidWorks train model](cad/train/train.SLDPRT) · [Single-point prototype CAD and STL files](cad/single-point-prototype/) · [Mechanical design files](cad/)

## Power electronics and simulation

The electrical design is progressing from a breadboard prototype to a custom KiCad motherboard. The single-point levitation schematic documents the ESP32 DevKit, LM2596S buck converter, TC4427 gate driver, MOSFET switching circuit, INA219 current monitor and QRE1113 optical feedback sensor used in the prototype. The editable KiCad project includes the custom module symbols. Separate development files cover the motherboard schematic and PCB layout, and an LTspice model of the electromagnet switching circuit.

[Single-point levitation schematic (PDF)](pcb/single-point-levitation/Single_point_levitation.pdf) · [Editable KiCad prototype project](pcb/single-point-levitation/)

[KiCad motherboard and schematic projects](pcb/) · [LTspice electromagnet circuit](simulation/ltspice/electromagnet/)

### Electromagnet switching simulation

![LTspice coil-current startup response and PWM signal](simulation/ltspice/electromagnet/results/coil-current-transient.png)

At 20 kHz PWM and 10% duty cycle, the simulated coil current settles near 280 mA. The reported average is 280.26 mA, with approximately 7.5 mA peak-to-peak steady-state ripple.

[Simulation results, waveform details and measurement](simulation/ltspice/electromagnet/#transient-simulation-results)

The PCB and simulation are development snapshots; fabrication and system-level validation are pending.

## Development roadmap

| Milestone | Status |
| --- | --- |
| Initial concept and architecture selection | Complete |
| Custom electromagnet design and characterization | Complete |
| MOSFET driver, PWM and optical feedback prototyping | Demonstrated |
| Single-point closed-loop levitation | Demonstrated |
| Train mechanical design and packaging | In progress |
| Custom integrated PCB | In development |
| Multi-point suspension and guidance | Planned |
| Linear propulsion and complete guideway testing | Planned |

[Original development roadmap](docs/development-roadmap.md) · [Design decision records](docs/design-decisions/) · [Engineering notebook](docs/engineering-notebook/)

## Repository structure

| Directory | Contents |
| --- | --- |
| [docs/](docs/) | Architecture history, design decisions, engineering notebook and concept drawings |
| [cad/](cad/) | SolidWorks prototype assembly, parts, STL exports and train models |
| [electronics/](electronics/) | Bill of materials and electrical design documentation |
| [firmware/](firmware/) | ESP32 embedded feedback-control sketch |
| [simulation/](simulation/) | Electromagnet LTspice circuit and simulation notes |
| [pcb/](pcb/) | Breadboard prototype schematic, custom KiCad symbols and motherboard layout |
| [testing/](testing/) | Experiment procedures, calculations, reports and validation |
| [media/](media/) | Prototype photos and demonstration videos |

## Original train concept

![Original train concept, revision 2](docs/visuals/concept-art/ConceptArtV2.png)

*Early concept illustration; the suspension and mechanical architecture have evolved since this drawing.*

[Full-resolution concept drawing](docs/visuals/concept-art/ConceptArtV2.pdf)
