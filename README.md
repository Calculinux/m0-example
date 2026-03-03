# picocalc M0 GPIO1_B1 Blink Test

Bare-metal Cortex-M0 firmware for RK3506 / picocalc to sanity-check the M0 core
by blinking the external LED connected to `GPIO1_B1` (global GPIO #41).

## Prerequisites

- `arm-none-eabi-gcc` and `arm-none-eabi-objcopy` in PATH.
- A way to load M0 firmware to `0xFFF84000`:
  - Either via AMP image (Rockchip / Luckfox AMP setup), or
  - Via a remoteproc driver such as `rk3506-mcu` (`/sys/class/remoteproc/remoteprocX`).

## Build

```bash
make
```

This produces:

- `m0-gpio1_b1-blink.elf` – ELF image
- `m0-gpio1_b1-blink.bin` – raw binary at 0xFFF84000

## Load (example with remoteproc)

**Adjust paths and remoteproc index for your system.**

echo stop  > /sys/class/remoteproc/remoteproc0/state
echo /path/to/m0-gpio1_b1-blink.elf > /sys/class/remoteproc/remoteproc0/firmware
echo start > /sys/class/remoteproc/remoteproc0/state
