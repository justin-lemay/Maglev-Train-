# Electromagnet characterization spreadsheet data

Original CSV exports of the characterization spreadsheets, accompanying the [technical report](../electromagnet-characterization-report.pdf). The exports are preserved as supplied; only filenames have been standardized for repository navigation.

## Measurement and characterization sheets

| CSV | Contents |
| --- | --- |
| [Coil information](measurements/coil-information.csv) | Preliminary and final-prototype coil metadata, including partially completed entries |
| [Force tests](measurements/force-tests.csv) | Individual force trials, current, air gap, turn count, temperature, voltage, resistance and notes |
| [Preliminary repulsion comparison](measurements/preliminary-repulsion-comparison.csv) | Full-steel, air-core and hybrid-core comparison |
| [Thermal tests](measurements/thermal-tests.csv) | Heating and cooling measurements and supporting spreadsheet tables |

## Analysis sheets

| CSV | Contents |
| --- | --- |
| [Force comparison by current](analysis/force-current-comparison.csv) | Experimental force magnitudes and theoretical predictions at 2, 4 and 6 mm |
| [Force pivot table](analysis/force-pivot-table.csv) | Aggregated force measurements and supporting tables |
| [Thermal comparison](analysis/thermal-comparison.csv) | Experimental and theoretical temperature-versus-time comparisons |

## Data interpretation

- The force measurements preserve their recorded sign convention (gf); the current-comparison sheet reports force magnitudes. Refer to the technical report for the test apparatus and interpretation.
- The force-test sheet contains 54 recorded force trials across the 2, 4 and 6 mm gaps; uncompleted 8 mm rows are retained.
- Blank cells are missing or unrecorded values, not zero measurements. The coil and thermal sheets contain multiple tables and intentionally retain their spreadsheet layout.
- The comparison and pivot sheets contain derived or aggregated results, not independent trials.

The [initial experiment templates](../../electromagnet_v1/templates/) and [theoretical thermal dataset](../../electromagnet_v1/models/thermal-theoretical.csv) remain separate.

[View accompanying experimental and analytical graphs](../#experimental-graphs).
