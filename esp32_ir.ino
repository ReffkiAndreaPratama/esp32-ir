// ============================================================
//  ESP32 IR Universal - pelajari & kirim kode remote (AC/TV/dll.)
//  Lalu hubungkan ke IOT Hub: device "on"/"off" -> URL perintah IR.
//
//  Library (Library Manager): IRremote (versi 4.x)
//
//  Wiring:
//    Modul receiver IR (VS1838 ke-3) : OUT -> GPIO15, VCC 3V3, GND
//    LED IR pengirim                : anoda -> GPIO4 lewat resistor 100-330 ohm
// ============================================================

#include <WiFi.h>
#include <WebServer.h>
#include <IRremote.h>

// ---------- konfigurasi ----------
#define WIFI_SSID "ISI_SSID_WIFI"
#define WIFI_PASS "ISI_PASSWORD_WIFI"

#define IR_RECEIVE_PIN 15
#define IR_SEND_PIN 4
#define WEB_PORT 80

WebServer server(WEB_PORT);

struct Learned {
  bool valid = false;
  uint32_t code = 0;
  uint16_t address = 0;
  uint16_t command = 0;
  uint8_t bits = 0;
  String protocol = "-";
  uint16_t rawLen = 0;
  uint16_t raw[512];
} learned;

String hexCode(uint32_t value) {
  char buf[12];
  snprintf(buf, sizeof(buf), "0x%08X", value);
  return String(buf);
}

// ---------------------------------------------------------- belajar kode IR
void learnIR() {
  if (!IrReceiver.decode()) return;

  IRData &data = IrReceiver.decodedIRData;
  if (data.protocol != UNKNOWN && data.rawDataPtr != nullptr) {
    uint16_t rawlen = data.rawDataPtr->rawlen;
    uint16_t *rawbuf = data.rawDataPtr->rawbuf;

    learned.valid = true;
    learned.protocol = getProtocolString(data.protocol);
    learned.code = data.decodedRawData;
    learned.address = data.address;
    learned.command = data.command;
    learned.bits = data.numberOfBits;
    learned.rawLen = 0;
    // rawbuf[0] adalah gap awal - mulai dari indeks 1
    for (uint16_t i = 1; i < rawlen && learned.rawLen < 512; i++) {
      learned.raw[learned.rawLen++] = rawbuf[i];
    }
    Serial.printf("Diterima: %s code=%s addr=%d cmd=%d bits=%d\n",
                  learned.protocol.c_str(), hexCode(learned.code).c_str(),
                  learned.address, learned.command, learned.bits);
  }
  IrReceiver.resume();
}

// ---------------------------------------------------------- halaman & API
const char PAGE_HTML[] PROGMEM = R"HTML(
<!DOCTYPE html><html lang="id"><head><meta charset="utf-8">
<meta name="viewport" content="width=device-width,initial-scale=1">
<title>IR Remote</title>
<style>
body{font-family:system-ui,sans-serif;background:#f3efe6;color:#131313;margin:0;padding:20px}
.card{max-width:520px;margin:0 auto;background:#fffdf7;border:2px solid #131313;border-radius:14px;box-shadow:4px 4px 0 #131313;padding:16px}
h1{font-size:18px;margin:0 0 10px}
pre{background:#131313;color:#c9f45f;border-radius:8px;padding:10px;overflow:auto;font-size:12px}
button{background:#c9f45f;border:2px solid #131313;border-radius:8px;padding:8px 14px;font-weight:800;cursor:pointer;box-shadow:2px 2px 0 #131313;margin:3px}
button:active{transform:translate(2px,2px);box-shadow:none}
</style></head><body>
<div class="card">
<h1>IR Remote</h1>
<p>Arahkan remote ke receiver lalu tekan tombol.</p>
<pre id="out">memuat…</pre>
<button onclick="learn()">Lihat kode terakhir</button>
<button onclick="send()">Kirim ulang kode terakhir</button>
<script>
async function refresh(){
  const d = await fetch('/api/ir/learn').then(r=>r.json());
  document.getElementById('out').textContent = d.valid
    ? 'protocol: '+d.protocol+'\\ncode: '+d.code+'\\naddress: '+d.address+'\\ncommand: '+d.command+'\\nbits: '+d.bits
    : 'Belum ada kode. Tekan tombol remote dulu.';
}
function learn(){ refresh(); }
function send(){ fetch('/api/ir/send').then(()=>setTimeout(refresh,500)); }
refresh(); setInterval(refresh, 3000);
</script>
</div></body></html>
)HTML";

void setup() {
  Serial.begin(115200);

  IrReceiver.begin(IR_RECEIVE_PIN, false);
  IrSender.begin(IR_SEND_PIN);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  unsigned long start = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - start < 15000) delay(300);
  Serial.println(WiFi.localIP());

  server.on("/", []() { server.send_P(200, "text/html", PAGE_HTML); });

  server.on("/api/ir/learn", []() {
    String json = "{\"valid\":" + String(learned.valid ? "true" : "false");
    if (learned.valid) {
      json += ",\"protocol\":\"" + learned.protocol + "\"";
      json += ",\"code\":\"" + hexCode(learned.code) + "\"";
      json += ",\"address\":" + String(learned.address);
      json += ",\"command\":" + String(learned.command);
      json += ",\"bits\":" + String(learned.bits);
    }
    json += "}";
    server.send(200, "application/json", json);
  });

  server.on("/api/ir/send", []() {
    if (!learned.valid) {
      server.send(400, "application/json", "{\"ok\":false,\"message\":\"belum ada kode dipelajari\"}");
      return;
    }
    IrSender.sendRaw(learned.raw, learned.rawLen, 38);
    server.send(200, "application/json", "{\"ok\":true,\"sent\":\"raw\"}");
  });

  // Kirim kode NEC langsung (untuk tombol "on"/"off" di IOT Hub):
  //   http://IP-ESP32/api/ir/nec?addr=4&cmd=8
  server.on("/api/ir/nec", []() {
    if (!server.hasArg("addr") || !server.hasArg("cmd")) {
      server.send(400, "application/json", "{\"ok\":false,\"message\":\"perlu addr dan cmd\"}");
      return;
    }
    uint16_t addr = server.arg("addr").toInt();
    uint16_t cmd = server.arg("cmd").toInt();
    IrSender.sendNEC(addr, cmd, 0);
    server.send(200, "application/json", "{\"ok\":true,\"sent\":\"nec\"}");
  });

  server.begin();
  Serial.println("IR web server siap");
}

void loop() {
  server.handleClient();
  learnIR();
  delay(5);
}
