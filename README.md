# vidor-wifinina-fast

[![DOI](https://zenodo.org/badge/DOI/10.5281/zenodo.25395242.svg)](https://doi.org/10.5281/zenodo.25395242)

A faster WiFi driver for the **Arduino MKR Vidor 4000**: 8–13× shorter send and receive times for kilobyte-sized messages.

On the Vidor, the SAMD21 does not reach the NINA-W102 WiFi module directly. Every SPI byte goes through an RPC to an SPI master inside the FPGA. The stock WiFiNINA driver makes one such RPC per byte (about 1.1 ms per byte) and polls for write completion every 100 ms. Users have reported the resulting slow WiFi since 2020 ([ArduinoCore-samd #518](https://github.com/arduino/ArduinoCore-samd/issues/518), [forum](https://forum.arduino.cc/t/652407)).

This repository contains patched copies of **WiFiNINA 1.3.0** and **VidorPeripherals 1.1.0** with three changes:

1. **Bulk send.** A message is passed to the FPGA with one RPC per `sendData` command (up to 1016 B) instead of one RPC per byte. `WiFiClient::write` splits larger buffers into several commands. It also retries for up to 2 s when the NINA send buffer is full, instead of silently dropping the rest.
2. **Bulk receive.** `WiFiClient::read(buf, n)` reads each reply of up to 1011 B with one RPC. The factory FPGA bitstream drops the first two bytes of every multi-byte SPI read. The read is therefore started so that the two lost bytes are two constant header bytes, and the length and end marker are checked.
3. **Fast write acknowledgement.** The driver polls for write completion every 1 ms instead of every 100 ms, with the same 2.5 s timeout.

Message timing on the MKR Vidor 4000 over WiFi, sending to and receiving from a PC (mean per message):

| Message | Stock send | Fast send | Stock receive | Fast receive |
|---|---|---|---|---|
| 1088 B | — | — | 1251 ms | 158 ms |
| 1184 B | 1377 ms | 142 ms | — | — |
| 4096 B | 4690 ms | 382 ms | 4547 ms | 349 ms |

Board power hardly changes between the two drivers (about 1.32 W with WiFi on), so energy per message falls by the same factor.

## Install

1. Close the Arduino IDE. Move any existing `WiFiNINA` and `VidorPeripherals` folders out of your sketchbook `libraries/` folder.
2. Copy the `WiFiNINA` and `VidorPeripherals` folders of this repository into `libraries/`.
3. Use the board with NINA firmware 1.0.0 or 1.1.0. WiFiNINA 1.3.0 is the last version that works with them on the Vidor.

With `arduino-cli`:

```sh
arduino-cli compile --fqbn arduino:samd:mkrvidor4000 --libraries /path/to/vidor-wifinina-fast your_sketch
```

## Use

There is nothing to change in existing sketches: the fast path is on by default. To compare with the stock driver at run time:

```cpp
#include <WiFiNINA.h>
vidor_fast = false;   // stock behaviour
vidor_fast = true;    // fast data path (default)
```

`vidor_rx_errors` counts bulk replies whose framing did not check out. Their data is dropped, so close and reopen the connection when it increases.

On other boards (MKR WiFi 1010, Nano 33 IoT, ...) the bulk paths are not compiled. The only active changes there are the 1 ms poll and the send retry.

### Saving SRAM

Build with `-DFPGA_UART_INTERFACES_COUNT=0 -DFPGA_I2C_INTERFACES_COUNT=0` to drop the unused FPGA UART and I²C objects. This frees about 8 KB of SRAM. Do it only if your sketch does not use the FPGA UARTs or `WireFPGA*`.

## Try it

`WiFiNINA/examples/VidorFastBench` sends messages of 32–1568 B to an echo server and checks every byte of the echo. It prints the mean send and receive time with both drivers. On the PC run:

```sh
python3 tools/echo_server.py   # port 5000
```

Set the WiFi credentials and the PC address in `arduino_secrets.h`, then upload the sketch and open the serial monitor.

## Tested with

- Arduino SAMD core 1.8.14
- NINA firmware 1.0.0
- the factory bitstream shipped with VidorPeripherals 1.1.0
- TCP client (`WiFiClient`)

In our tests, one received message out of 1341 failed the check. The UDP, server and TLS paths use the same code but have not been tested.

The bulk receive relies on the 2-byte offset of the factory bitstream, so it will not work with a custom FPGA image that changes the SPI master.

## Citation

If you use this driver, please cite: *Execution and Evaluation of ML-KEM on Arduino MKR VIDOR 4000*, DISTIL-IoT 2027 (to appear).

## Acknowledgements

This driver was developed with the help of Claude Opus 5.5 (Anthropic).

## License

GNU Lesser General Public License v2.1, the license of the original libraries ([LICENSE](LICENSE)). The original Arduino copyright notices are kept, and every modified file is marked. All changes are listed in [CHANGES.md](CHANGES.md).
