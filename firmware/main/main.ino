#include <WiFi.h>
#include <WiFiClientSecure.h>
#include <HTTPClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <ArduinoJson.h>

const char* WIFI_SSID = "ssid";
const char* WIFI_PASS = "pass";
const char* API_KEY   = "API";
const char* MODEL     = "gemini-3.5-flash-lite";

#define OLED_W 128
#define OLED_H 32
#define OLED_ADDR 0x3C

#define PIN_UP   18
#define PIN_MID  19
#define PIN_DOWN 23

#define DEBOUNCE 220
#define DUAL_MS  150
#define SEND_MS  2000

const char* ITEMS[] = {
  "A","B","C","D","E","F","G","H","I","J","K","L","M",
  "N","O","P","Q","R","S","T","U","V","W","X","Y","Z",
  "SPACE","?",".",",","!","-"
};
const int ITEM_N = sizeof(ITEMS) / sizeof(ITEMS[0]);

Adafruit_SSD1306 oled(OLED_W, OLED_H, &Wire, -1);

enum Mode { TYPE_MODE, ANS_MODE };
Mode mode = TYPE_MODE;

String buf = "", lines[16];
int lineCount = 0, scrollIdx = 0, sel = 0;

bool upPrev = 0, dnPrev = 0, midDown = 0, midSent = 0, dualFired = 0;
unsigned long upAt = 0, dnAt = 0, midAt = 0, dualAt = 0, lastMove = 0, midLock = 0;

int wrapText(const String& s, int cols, String* out, int cap) {
  int n = 0, i = 0, len = s.length();
  while (i < len && n < cap) {
    while (i < len && s[i] == ' ') i++;
    if (i >= len) break;
    int start = i, space = -1, p = i;
    while (p < len && p - start < cols) {
      if (s[p] == ' ') space = p;
      p++;
    }
    int end;
    if (p >= len) { end = len; i = len; }
    else if (space > start) { end = space; i = space + 1; }
    else {
      int sp = s.indexOf(' ', p);
      end = (sp < 0) ? len : sp;
      i = (sp < 0) ? len : sp + 1;
    }
    out[n++] = s.substring(start, end);
  }
  return n;
}

void showMsg(const char* head, const String& body) {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.println(head);
  String tmp[4];
  int n = wrapText(body, OLED_W / 6, tmp, 4);
  for (int i = 0; i < n; i++) {
    oled.setCursor(0, 10 + i * 8);
    oled.println(tmp[i]);
  }
  oled.display();
}

void drawType() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  String tail = buf.length() > 19 ? buf.substring(buf.length() - 19) : buf;
  oled.print(">" + tail + "_");
  oled.drawFastHLine(0, 9, OLED_W, SSD1306_WHITE);

  const char* cur = ITEMS[sel];
  oled.setTextSize(strcmp(cur, "SPACE") == 0 ? 2 : 3);
  oled.setCursor(4, strcmp(cur, "SPACE") == 0 ? 13 : 11);
  oled.print(cur);
  oled.display();
}

void drawAns() {
  oled.clearDisplay();
  oled.setTextSize(1);
  oled.setTextColor(SSD1306_WHITE);
  oled.setCursor(0, 0);
  oled.print("ANS");
  int maxRows = (OLED_H - 10) / 8;
  for (int i = 0; i < maxRows && scrollIdx + i < lineCount; i++) {
    oled.setCursor(0, 10 + i * 8);
    oled.print(lines[scrollIdx + i]);
  }
  if (scrollIdx + maxRows < lineCount) {
    oled.setCursor(OLED_W - 6, OLED_H - 8);
    oled.print("v");
  }
  oled.display();
}

String queryGemini(const String& q) {
  WiFiClientSecure client;
  client.setInsecure();
  HTTPClient http;
  String url = "https://generativelanguage.googleapis.com/v1beta/models/" + String(MODEL) + ":generateContent?key=" + API_KEY;
  if (!http.begin(client, url)) return "HTTP fail";

  http.addHeader("Content-Type", "application/json");
  http.setTimeout(20000);

  JsonDocument req;
  req["systemInstruction"]["parts"][0]["text"] = "Give very short answers of 3 to 6 complete words. Never cut a sentence short.";
  req["contents"][0]["parts"][0]["text"] = q;

  String body;
  serializeJson(req, body);
  int code = http.POST(body);
  if (code <= 0) { http.end(); return http.errorToString(code); }

  String resp = http.getString();
  http.end();
  if (code != 200) return "API " + String(code);

  JsonDocument res;
  if (deserializeJson(res, resp)) return "JSON err";
  const char* t = res["candidates"][0]["content"]["parts"][0]["text"];
  return t ? String(t) : "Empty";
}

void ask(const String& q) {
  String clean = q;
  clean.trim();
  if (!clean.length()) return;

  showMsg("GEMINI", "Thinking...");

  String ans = queryGemini(clean);
  ans.replace('\n', ' ');
  ans.replace('\r', ' ');
  ans.trim();

  lineCount = wrapText(ans, OLED_W / 6, lines, 16);
  scrollIdx = 0;
  mode = ANS_MODE;
  drawAns();
}

void readButtons() {
  unsigned long now = millis();
  int u = !digitalRead(PIN_UP);
  int m = !digitalRead(PIN_MID);
  int d = !digitalRead(PIN_DOWN);
  int count = u + m + d;

  if (count >= 2) {
    midDown = upPrev = dnPrev = 0;
    if (!dualAt) { dualAt = now; dualFired = 0; }
    else if (!dualFired && now - dualAt >= DUAL_MS) {
      dualFired = 1;
      if (mode == TYPE_MODE && buf.length()) {
        buf.remove(buf.length() - 1);
        lastMove = now;
        drawType();
      }
    }
    return;
  }
  if (dualAt) {
    if (!count) { dualAt = 0; lastMove = now; midLock = now + DEBOUNCE; }
    return;
  }

  if (!m) {
    if (u && !upPrev) { upPrev = 1; upAt = now; }
    else if (!u && upPrev) {
      upPrev = 0;
      if (now - upAt >= 25 && now - lastMove >= DEBOUNCE) {
        lastMove = now;
        if (mode == TYPE_MODE) { sel = (sel - 1 + ITEM_N) % ITEM_N; drawType(); }
        else if (scrollIdx > 0) { scrollIdx--; drawAns(); }
      }
    }
    if (d && !dnPrev) { dnPrev = 1; dnAt = now; }
    else if (!d && dnPrev) {
      dnPrev = 0;
      if (now - dnAt >= 25 && now - lastMove >= DEBOUNCE) {
        lastMove = now;
        if (mode == TYPE_MODE) { sel = (sel + 1) % ITEM_N; drawType(); }
        else {
          int maxScroll = max(0, lineCount - (OLED_H - 10) / 8);
          if (scrollIdx < maxScroll) { scrollIdx++; drawAns(); }
        }
      }
    }
  } else { upPrev = dnPrev = 0; }

  if (now < midLock) return;

  if (m && !midDown) { midDown = 1; midSent = 0; midAt = now; }
  else if (m && midDown && mode == TYPE_MODE && !midSent && now - midAt >= SEND_MS) {
    midSent = 1;
    ask(buf);
  } else if (!m && midDown) {
    unsigned long held = now - midAt;
    midDown = 0;
    if (held < 25 || midSent) return;
    if (mode == ANS_MODE) { mode = TYPE_MODE; buf = ""; lastMove = now; drawType(); }
    else {
      buf += (strcmp(ITEMS[sel], "SPACE") == 0) ? " " : ITEMS[sel];
      drawType();
    }
  }
}

void setup() {
  pinMode(PIN_UP, INPUT_PULLUP);
  pinMode(PIN_MID, INPUT_PULLUP);
  pinMode(PIN_DOWN, INPUT_PULLUP);

  Wire.begin(4, 15);
  if (!oled.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR)) while (1) delay(1000);

  showMsg("WIFI", "Connecting...");
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  while (WiFi.status() != WL_CONNECTED) delay(400);

  drawType();
}

void loop() {
  readButtons();
}
