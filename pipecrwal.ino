#include <ESP8266WiFi.h>
#include <ESP8266WebServer.h>

const char* ssid     = "Pipe_Inspection";
const char* password = "12345678";

ESP8266WebServer server(80);

#define IN1       D1
#define IN2       D2
#define IN3       D3
#define IN4       D6
#define TRIG_PIN  D5
#define ECHO_PIN  D7
#define MQ2_PIN   A0

int   gasValue  = 0;
float distance  = 0;

float readDistance() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(4);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);
  long dur = pulseIn(ECHO_PIN, HIGH, 30000);
  if (dur == 0) return -1;
  return dur * 0.034 / 2.0;
}

String html = R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<meta name="viewport" content="width=device-width, initial-scale=1">
<meta http-equiv="refresh" content="2">
<title>Pipe Inspection Bot</title>
<style>
  * { box-sizing: border-box; margin: 0; padding: 0; }
  body { font-family: Arial; text-align: center; background: #0d1117; color: #e0e0e0; padding: 12px; }
  h1   { color: #00d4ff; font-size: 20px; margin: 10px 0 2px; }
  p.sub { color: #888; font-size: 12px; margin-bottom: 14px; }

  .sensor-row {
    display: flex;
    gap: 10px;
    max-width: 360px;
    margin: 0 auto 14px;
  }
  .sensor-box {
    flex: 1;
    background: #161b22;
    border: 1px solid #30363d;
    border-radius: 14px;
    padding: 14px 8px;
  }
  .sensor-val  { font-size: 30px; font-weight: bold; }
  .sensor-unit { font-size: 13px; color: #888; }
  .sensor-lbl  { font-size: 11px; color: #888; margin-top: 4px; }

  .gas-banner {
    display: none;
    background: #ff330022;
    border: 2px solid #ff3300;
    border-radius: 12px;
    padding: 10px;
    margin: 0 auto 14px;
    max-width: 360px;
    color: #ff5533;
    font-weight: bold;
    font-size: 15px;
    animation: flash 0.5s infinite;
  }
  .gas-banner.show { display: block; }

  .badge {
    display: inline-block;
    font-size: 13px;
    font-weight: bold;
    padding: 4px 14px;
    border-radius: 20px;
    margin-top: 6px;
  }
  .badge-safe   { background: #00cc4422; color: #00cc44; }
  .badge-warn   { background: #ff990022; color: #ff9900; }
  .badge-danger { background: #ff330022; color: #ff3300; animation: flash 0.5s infinite; }

  .grid {
    display: inline-grid;
    grid-template-columns: repeat(3, 90px);
    gap: 8px;
    margin: 4px auto 8px;
  }
  button {
    height: 62px; font-size: 13px; font-weight: bold;
    border: none; border-radius: 10px;
    background: #0077cc; color: white; cursor: pointer;
  }
  button:active { background: #005fa3; }
  .stop  { background: #cc2200; }
  .blank { visibility: hidden; }
  #status { font-size: 15px; font-weight: bold; color: #00d4ff; margin: 6px 0 10px; }

  @keyframes flash { 0%,100%{opacity:1} 50%{opacity:0.3} }
</style>
</head>
<body>

<h1>&#128295; Pipe Inspection Bot</h1>
<p class="sub">4WD &middot; Ultrasonic &middot; Gas Sensor</p>

<div class="gas-banner GASBANNERCLASS">
  &#9888; GAS LEAK DETECTED! Level: GASVAL &nbsp;&mdash; DANGER!
</div>

<div class="sensor-row">
  <div class="sensor-box">
    <div class="sensor-val" style="color:#00d4ff">DISTVAL</div>
    <div class="sensor-unit">cm</div>
    <div class="sensor-lbl">&#128207; Distance</div>
  </div>
  <div class="sensor-box">
    <div class="sensor-val GASVALCOLOR">GASVAL</div>
    <div class="sensor-unit">ppm</div>
    <div class="sensor-lbl">&#128165; Gas Level</div>
    <div class="badge BADGECLASS">GASSTATUS</div>
  </div>
</div>

<div class="grid">
  <div class="blank"></div>
  <button ontouchstart="cmd('f')" ontouchend="cmd('s')"
          onmousedown="cmd('f')"  onmouseup="cmd('s')">&#9650;<br>FWD</button>
  <div class="blank"></div>

  <button ontouchstart="cmd('l')" ontouchend="cmd('s')"
          onmousedown="cmd('l')"  onmouseup="cmd('s')">&#9664;<br>LEFT</button>
  <button class="stop" onclick="cmd('s')">&#9632;<br>STOP</button>
  <button ontouchstart="cmd('r')" ontouchend="cmd('s')"
          onmousedown="cmd('r')"  onmouseup="cmd('s')">&#9654;<br>RIGHT</button>

  <div class="blank"></div>
  <button ontouchstart="cmd('b')" ontouchend="cmd('s')"
          onmousedown="cmd('b')"  onmouseup="cmd('s')">&#9660;<br>BWD</button>
  <div class="blank"></div>
</div>

<div id="status">&#9632; STOPPED</div>

<script>
function cmd(x) {
  fetch('/cmd?m=' + x).catch(()=>{});
  const labels = {
    f: '&#9650; MOVING FORWARD',
    b: '&#9660; MOVING BACKWARD',
    l: '&#9664; TURNING LEFT',
    r: '&#9654; TURNING RIGHT',
    s: '&#9632; STOPPED'
  };
  document.getElementById('status').innerHTML = labels[x] || 'STOPPED';
}
</script>
</body>
</html>
)rawliteral";

String buildPage() {
  String page = html;

  // Distance — show --- if timeout (-1) or out of range
  String distStr;
  if (distance < 0 || distance > 400) {
    distStr = "---";
  } else {
    distStr = String((int)distance);
  }
  page.replace("DISTVAL", distStr);

  // Gas
  page.replace("GASVAL", String(gasValue));

  if (gasValue >= 200) {
    page.replace("GASBANNERCLASS", "show");
    page.replace("GASVALCOLOR",    "style=\"color:#ff3300\"");
    page.replace("BADGECLASS",     "badge-danger");
    page.replace("GASSTATUS",      "&#9888; DANGER");
  } else if (gasValue >= 100) {
    page.replace("GASBANNERCLASS", "");
    page.replace("GASVALCOLOR",    "style=\"color:#ff9900\"");
    page.replace("BADGECLASS",     "badge-warn");
    page.replace("GASSTATUS",      "WARNING");
  } else {
    page.replace("GASBANNERCLASS", "");
    page.replace("GASVALCOLOR",    "style=\"color:#00cc44\"");
    page.replace("BADGECLASS",     "badge-safe");
    page.replace("GASSTATUS",      "&#10003; SAFE");
  }

  return page;
}

void setup() {
  Serial.begin(115200);
  delay(100);

  Serial.println("\n================================");
  Serial.println("   PIPE INSPECTION BOT");
  Serial.println("================================");

  pinMode(IN1,      OUTPUT);
  pinMode(IN2,      OUTPUT);
  pinMode(IN3,      OUTPUT);
  pinMode(IN4,      OUTPUT);
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  stopMotors();

  WiFi.mode(WIFI_AP);
  WiFi.softAP(ssid, password);
  Serial.print("IP: "); Serial.println(WiFi.softAPIP());

  server.on("/", []() {
    server.send(200, "text/html", buildPage());
  });

  server.on("/cmd", []() {
    if (!server.hasArg("m")) { server.send(400); return; }
    String m = server.arg("m");
    if      (m == "f") { forward();    Serial.println("[MOTOR] FORWARD");  }
    else if (m == "b") { backward();   Serial.println("[MOTOR] BACKWARD"); }
    else if (m == "l") { left();       Serial.println("[MOTOR] LEFT");     }
    else if (m == "r") { right();      Serial.println("[MOTOR] RIGHT");    }
    else               { stopMotors(); Serial.println("[MOTOR] STOP");     }
    server.send(200, "text/plain", "OK");
  });

  server.begin();
  Serial.println("Ready! Open -> 192.168.4.1");
  Serial.println("================================\n");
}

void loop() {
  server.handleClient();

  static unsigned long lastRead = 0;
  if (millis() - lastRead >= 100) {
    lastRead = millis();

    distance = readDistance();
    gasValue = analogRead(MQ2_PIN);

    if (distance < 0) {
      Serial.print("Distance: TIMEOUT (check wiring)");
    } else {
      Serial.print("Distance: ");
      Serial.print((int)distance);
      Serial.print(" cm");
    }
    Serial.print("  |  Gas: ");
    Serial.println(gasValue);
  }
}

// ---- Motor functions ----
void forward()   { digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);  digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);  }
void backward()  { digitalWrite(IN1,LOW);  digitalWrite(IN2,HIGH); digitalWrite(IN3,LOW);  digitalWrite(IN4,HIGH); }
void left()      { digitalWrite(IN1,LOW);  digitalWrite(IN2,HIGH); digitalWrite(IN3,HIGH); digitalWrite(IN4,LOW);  }
void right()     { digitalWrite(IN1,HIGH); digitalWrite(IN2,LOW);  digitalWrite(IN3,LOW);  digitalWrite(IN4,HIGH); }
void stopMotors(){ digitalWrite(IN1,LOW);  digitalWrite(IN2,LOW);  digitalWrite(IN3,LOW);  digitalWrite(IN4,LOW);  } 
