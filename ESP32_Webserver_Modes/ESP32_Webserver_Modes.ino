#include <WiFi.h>
#include <WebServer.h>
#include <uri/UriBraces.h>

// WiFi Credentials (for Access Point mode)
const char* ssid = "ESP32_Control";
const char* password = "password123";

// Web Server on port 80
WebServer server(80);

// Enum for the three modes
enum Mode {
  STOP,
  STAIR_CLIMBING,
  NORMAL
};

Mode currentMode = STOP;

// HTML page template
const char index_html[] PROGMEM = R"rawliteral(
<!DOCTYPE HTML><html>
<head>
  <title>ESP32 Mode Control</title>
  <meta name="viewport" content="width=device-width, initial-scale=1">
  <style>
    body { font-family: Arial; text-align: center; margin: 0px auto; padding-top: 30px; background-color: #f0f0f0; }
    .button { padding: 20px 40px; font-size: 24px; text-align: center; cursor: pointer; outline: none; color: #fff; background-color: #4CAF50; border: none; border-radius: 15px; box-shadow: 0 9px #999; width: 80%; margin: 10px; transition: 0.3s; }
    .button:hover { background-color: #3e8e41 }
    .button:active { background-color: #3e8e41; box-shadow: 0 5px #666; transform: translateY(4px); }
    .stop { background-color: #f44336; }
    .stop:hover { background-color: #da190b; }
    .climb { background-color: #2196F3; }
    .climb:hover { background-color: #0b7dda; }
    .normal { background-color: #ff9800; }
    .normal:hover { background-color: #e68a00; }
    .status { font-size: 20px; margin-bottom: 30px; padding: 10px; background: #fff; display: inline-block; border-radius: 10px; }
    .active-mode { font-weight: bold; color: #333; }
  </style>
</head>
<body>
  <h1>ESP32 Control</h1>
  <div class="status">
    Current Mode: <span id="mode" class="active-mode">%MODE%</span>
  </div>
  <div>
    <button class="button stop" onclick="setMode('stop')">STOP</button>
    <button class="button climb" onclick="setMode('climb')">STAIR CLIMBING</button>
    <button class="button normal" onclick="setMode('normal')">NORMAL</button>
  </div>
  <script>
    function setMode(mode) {
      var xhr = new XMLHttpRequest();
      xhr.open("GET", "/mode/" + mode, true);
      xhr.send();
      xhr.onreadystatechange = function() {
        if (this.readyState == 4 && this.status == 200) {
          document.getElementById("mode").innerHTML = this.responseText;
        }
      };
    }
  </script>
</body>
</html>
)rawliteral";

String getModeString() {
  switch(currentMode) {
    case STOP: return "STOP";
    case STAIR_CLIMBING: return "STAIR CLIMBING";
    case NORMAL: return "NORMAL";
    default: return "UNKNOWN";
  }
}

void handleRoot() {
  String html = String(index_html);
  html.replace("%MODE%", getModeString());
  server.send(200, "text/html", html);
}

void handleModeChange() {
  String modeStr = server.pathArg(0);
  
  if (modeStr == "stop") {
    currentMode = STOP;
    Serial.println("Mode changed to: STOP");
  } else if (modeStr == "climb") {
    currentMode = STAIR_CLIMBING;
    Serial.println("Mode changed to: STAIR CLIMBING");
  } else if (modeStr == "normal") {
    currentMode = NORMAL;
    Serial.println("Mode changed to: NORMAL");
  }
  
  server.send(200, "text/plain", getModeString());
}

void setup() {
  Serial.begin(115200);

  // Set up ESP32 as an Access Point
  Serial.println("Setting up Access Point...");
  WiFi.softAP(ssid, password);

  IPAddress IP = WiFi.softAPIP();
  Serial.print("AP IP address: ");
  Serial.println(IP);

  // Web Server routes
  server.on("/", handleRoot);
  server.on(UriBraces("/mode/{}"), handleModeChange);

  server.begin();
  Serial.println("HTTP server started");
}

void loop() {
  server.handleClient();

  // Mode Logic Execution
  static Mode lastExecutionMode = (Mode)-1;
  if (currentMode != lastExecutionMode) {
    Serial.print("Loop executing: ");
    Serial.println(getModeString());
    lastExecutionMode = currentMode;
  }

  switch(currentMode) {
    case STOP:
      // Code for STOP mode
      // e.g., stop motors, turn off LEDs
      break;

    case STAIR_CLIMBING:
      // Code for STAIR CLIMBING mode
      // e.g., specialized movement logic
      break;

    case NORMAL:
      // Code for NORMAL mode
      // e.g., regular movement or behavior
      break;
  }
  
  // Add a small delay to prevent watchdog issues if logic is empty
  delay(10);
}
