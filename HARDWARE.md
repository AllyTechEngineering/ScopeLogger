# Hardware Reference: Hantek 6022BE

Equipment limits and settings that the software depends on.

Source document: Hantek6022BE User's Manual, V1.0.5, Appendix A.

## 1. Equipment specifications

| Parameter | Value | Source |
|---|---|---|
| Channels | 2 | Manual |
| Vertical resolution | 8 bits per channel | Manual |
| Vertical range | 8 divisions (+/-4) | Manual |
| Volts per division, 1X probe | 20 mV to 5 V | Manual |
| Maximum input | +/-5 V | Manual |
| Input protection | 35 Vpk | Manual |
| Input impedance | 1 Mohm | Manual |
| DC accuracy, 200 mV to 5 V/div | +/-3% | Manual |
| DC accuracy, 20 mV to 100 mV/div | +/-6% | Manual |
| Maximum sample rate | 48 MSa/s | Manual |
| Maximum buffer | 1M samples | Manual |
| CAL output | About 1 kHz, 2 V peak to peak | Manual |

## 2. Derived values

| Parameter | Value | How |
|---|---|---|
| Counts per division | 32 | 256 levels / 8 divisions |
| Volts per count | volts per division / 32 x probe factor | Calculated |

## 3. Settings for a 0 to 5 V DC signal

| Setting | Value | Reason |
|---|---|---|
| Probe | 10X | Keeps the input far below +/-5 V |
| volt_div | 3 (200 mV/div) | Reads up to about 8 V at the probe tip |
| probe_factor | 10 | Matches the probe switch |
| Step size | 62.5 mV | 0.2 / 32 x 10 |

## 4. Library setting numbers

| volt_div | 0 | 1 | 2 | 3 | 4 | 5 | 6 | 7 |
|---|---|---|---|---|---|---|---|---|
| Volts per division | 0.02 | 0.05 | 0.1 | 0.2 | 0.5 | 1 | 2 | 5 |

time_div 14 selects 1 MSa/s.

## 5. Verification

| Check | Expected | Measured | Status |
|---|---|---|---|
| CAL signal, 1X, 1 V/div | About 2 V | 2.09 V | Done 2026-12-22 |
| Pot against a multimeter | Within +/-3% | | To do |