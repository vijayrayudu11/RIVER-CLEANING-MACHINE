#include <WiFi.h>
#include <WebServer.h>

// Wi-Fi Credentials
const char *ssid = "BoatController";
const char *password = "12345678";

WebServer server(80);

// Motor Pins
#define IN1 14 // Left motor forward
#define IN2 12 // Left motor backward
#define ENA 13 // Left motor enable (PWM)

#define IN3 5  // Right motor forward
#define IN4 4  // Right motor backward
#define ENB 0  // Right motor enable (PWM)

// PWM Channels
#define LEFT_MOTOR_CHANNEL 0
#define RIGHT_MOTOR_CHANNEL 1

// Speed (0–255)
int motorSpeed = 200;

void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  // Setup PWM
  ledcSetup(LEFT_MOTOR_CHANNEL, 1000, 8);
  ledcAttachPin(ENA, LEFT_MOTOR_CHANNEL);

  ledcSetup(RIGHT_MOTOR_CHANNEL, 1000, 8);
  ledcAttachPin(ENB, RIGHT_MOTOR_CHANNEL);

  stopMotors();

  // Start Wi-Fi AP
  WiFi.softAP(ssid, password);
  Serial.println("WiFi Started. Connect to 'BoatController' and open 192.168.4.1");

  // Routes
  server.on("/", handleRoot);
  server.on("/forward", forward);
  server.on("/backward", backward);
  server.on("/left", turnLeft);
  server.on("/right", turnRight);
  server.on("/stop", stopMotors);

  server.begin();
  Serial.println("Web server started.");
}

void loop() {
  server.handleClient();
}

// Web Page
void handleRoot() {
  server.send(200, "text/html", R"rawliteral(
<!DOCTYPE html>
<html>
<head>
<title>Boat Controller</title>
<style>
body { text-align: center; font-family: Arial; }
button { font-size: 20px; padding: 15px; margin: 10px; }
</style>
</head>
<body>
<h2>ESP32 Boat Controller</h2>

<button onclick="sendCommand('forward')">Forward</button><br>
<button onclick="sendCommand('left')">Left</button>
<button onclick="sendCommand('right')">Right</button><br>
<button onclick="sendCommand('backward')">Backward</button><br>
<button onclick="sendCommand('stop')">Stop</button>

<p id="status"></p>

<script>
function sendCommand(cmd) {
  var xhttp = new XMLHttpRequest();
  xhttp.onreadystatechange = function() {
    if (this.readyState == 4 && this.status == 200) {
      document.getElementById("status").innerText = this.responseText;
    }
  };
  xhttp.open("GET", "/" + cmd, true);
  xhttp.send();
}
</script>

</body>
</html>
)rawliteral");
}

// Motor Controls
void forward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  ledcWrite(LEFT_MOTOR_CHANNEL, motorSpeed);
  ledcWrite(RIGHT_MOTOR_CHANNEL, motorSpeed);

  server.send(200, "text/plain", "Moving Forward");
}

void backward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  ledcWrite(LEFT_MOTOR_CHANNEL, motorSpeed);
  ledcWrite(RIGHT_MOTOR_CHANNEL, motorSpeed);

  server.send(200, "text/plain", "Moving Backward");
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);

  ledcWrite(LEFT_MOTOR_CHANNEL, motorSpeed);
  ledcWrite(RIGHT_MOTOR_CHANNEL, motorSpeed);

  server.send(200, "text/plain", "Turning Right");
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);

  ledcWrite(LEFT_MOTOR_CHANNEL, motorSpeed);
  ledcWrite(RIGHT_MOTOR_CHANNEL, motorSpeed);

  server.send(200, "text/plain", "Turning Left");
}

void stopMotors() {
  ledcWrite(LEFT_MOTOR_CHANNEL, 0);
  ledcWrite(RIGHT_MOTOR_CHANNEL, 0);

  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);

  server.send(200, "text/plain", "Stopped");
}
