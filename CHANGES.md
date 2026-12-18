# Changes to the original libraries

Base versions: WiFiNINA 1.3.0 (tag `1.3.0` of arduino-libraries/WiFiNINA) and VidorPeripherals 1.1.0 (Arduino Library Manager release). Every modified file carries a "Modified 2026" note in its license header.

| File | Change |
|---|---|
| `WiFiNINA/src/utility/spi_drv.cpp` | `vidor_fast` and `vidor_rx_errors` globals. `sendBuffer`: on the Vidor, one bulk `SPIWIFI.transfer` of up to 1016 B. `waitResponseData16`: on the Vidor, when `getDataBuf` set an expected length, reads the whole reply with one bulk transfer, compensating the bitstream's 2-byte read offset and checking length and `END_CMD`. |
| `WiFiNINA/src/utility/server_drv.cpp` | `getDataBuf`: on the Vidor, calls `availData` first and requests at most `min(avail, 1011)` bytes. `checkDataSent`: 1 ms poll with a 2.5 s timeout instead of 25 × 100 ms. |
| `WiFiNINA/src/WiFiClient.cpp` | `write`: splits buffers into `sendData` commands of ≤ 1016 B; retries a refused command for up to 2 s. |
| `WiFiNINA/src/WiFiNINA.h` | Declares `vidor_fast` and `vidor_rx_errors`. |
| `WiFiNINA/examples/VidorFastBench/` | New example. |
| `VidorPeripherals/src/VidorSPI.cpp` | `transfer(buf, n)`: limit raised from 128 to 1016 B (the RPC buffer holds 2 + 254 words). |
| `VidorPeripherals/src/defines.h`, `VidorI2C.cpp` | `FPGA_UART_INTERFACES_COUNT` and `FPGA_I2C_INTERFACES_COUNT` can be overridden; the FPGA I²C objects are not built when the count is 0. |
