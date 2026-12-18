/*
  VidorFastBench: time per message on the MKR Vidor 4000, stock vs fast driver.

  Sends messages of several sizes to tools/echo_server.py, reads the echo back, checks every byte and prints the
  mean time to send and to receive one message, first with the stock driver (vidor_fast = false), then with the
  fast data path (vidor_fast = true).

  Run on the PC:  python3 tools/echo_server.py   (port 5000), and set the values in arduino_secrets.h.
*/
#include <WiFiNINA.h>
#include "arduino_secrets.h"

const uint16_t SIZES[] = {32, 800, 1088, 1184, 1568};
const int REPS = 5;
uint8_t buf[1568];
WiFiClient cli;

bool echo(uint16_t n, uint8_t seed, uint32_t &t_tx, uint32_t &t_rx) {
  for (uint16_t i = 0; i < n; i++) buf[i] = (uint8_t)(i * 31 + seed);
  uint32_t t0 = millis();
  if (cli.write(buf, n) != n) return false;
  t_tx += millis() - t0;
  t0 = millis();
  uint16_t got = 0;
  while (got < n && millis() - t0 < 10000) {
    int r = cli.read(buf + got, n - got);
    if (r > 0) got += r;
  }
  t_rx += millis() - t0;
  for (uint16_t i = 0; i < got; i++) if (buf[i] != (uint8_t)(i * 31 + seed)) return false;
  return got == n;
}

void setup() {
  Serial.begin(115200);
  while (!Serial);
  while (WiFi.begin(SECRET_SSID, SECRET_PASS) != WL_CONNECTED) delay(2000);
  Serial.println("driver,size_B,send_ms,recv_ms,ok");
  for (int fast = 0; fast <= 1; fast++) {
    vidor_fast = fast;
    for (uint16_t n : SIZES) {
      if (!cli.connected() && !cli.connect(SECRET_HOST, 5000)) { Serial.println("connect failed"); return; }
      uint32_t t_tx = 0, t_rx = 0;
      bool ok = true;
      for (int r = 0; r < REPS && ok; r++) ok = echo(n, r, t_tx, t_rx);
      if (!ok) cli.stop();  // a failed read leaves the stream out of sync
      Serial.print(fast ? "fast," : "stock,"); Serial.print(n); Serial.print(',');
      Serial.print(t_tx / (float)REPS, 1); Serial.print(','); Serial.print(t_rx / (float)REPS, 1);
      Serial.print(','); Serial.println(ok ? "yes" : "NO");
    }
  }
  Serial.print("bulk receive errors: "); Serial.println(vidor_rx_errors);
}

void loop() {}
