#include <WiFi.h>
#include <WebServer.h>

// Replace with your WiFi credentials
const char* ssid = "Redmi Note 11 Pro+ 5G";
const char* password = "12345678";

// Motor driver pins
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12

WebServer server(80);

// ===== Car Movement Functions (Updated with H-bridge logic comments and Serial Logging) =====
void moveForward() {
  // Left Motor (IN1=HIGH, IN2=LOW) -> Logic 10 (Forward)
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  // Right Motor (IN3=HIGH, IN4=LOW) -> Logic 10 (Forward)
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
  Serial.println("Command: FORWARD | L:(10), R:(10)");
}

void moveBackward() {
  // Left Motor (IN1=LOW, IN2=HIGH) -> Logic 01 (Backward)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  // Right Motor (IN3=LOW, IN4=HIGH) -> Logic 01 (Backward)
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
  Serial.println("Command: BACKWARD | L:(01), R:(01)");
}

void turnLeft() {
  // Left Motor (IN1=HIGH, IN2=LOW) -> Logic 10 (Forward)
  digitalWrite(IN1, HIGH); 
  digitalWrite(IN2, LOW);
  // Right Motor (IN3=LOW, IN4=HIGH) -> Logic 01 (Reverse/Brake to turn)
  digitalWrite(IN3, LOW); 
  digitalWrite(IN4, HIGH);
  Serial.println("Command: LEFT | L:(10), R:(01)");
}

void turnRight() {
  // Left Motor (IN1=LOW, IN2=HIGH) -> Logic 01 (Reverse/Brake to turn)
  digitalWrite(IN1, LOW); 
  digitalWrite(IN2, HIGH);
  // Right Motor (IN3=HIGH, IN4=LOW) -> Logic 10 (Forward)
  digitalWrite(IN3, HIGH); 
  digitalWrite(IN4, LOW);
  Serial.println("Command: RIGHT | L:(01), R:(10)");
}

void stopCar() {
  // Both Motors (INx=LOW, INy=LOW) -> Logic 00 (Coast/Stop)
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
  Serial.println("Command: STOP | L:(00), R:(00)");
}

// ===== HTML Page (Updated for Command Status Display) =====
String controlPage() {
  String html = R"rawliteral(
<!DOCTYPE html>
<html lang='en'>
<head>
<meta name='viewport' content='width=device-width, initial-scale=1.0'>
<title>ESP32 Smart Car Control</title>
<style>
  /* Base Styles for Dark, Professional Theme */
  body {
    background: linear-gradient(135deg, #1f2937 0%, #0d1117 100%);
    color: #f9fafb;
    font-family: 'Inter', sans-serif;
    text-align: center;
    margin: 0;
    padding: 20px;
    min-height: 100vh;
    display: flex;
    flex-direction: column;
    align-items: center;
    justify-content: center;
  }
  h2 { 
    margin: 0 0 10px; 
    color: #3b82f6; /* Blue 500 */
    font-weight: 700;
  }
  .status-bar {
    margin: 10px auto 10px; /* Reduced margin below status bars */
    padding: 10px 20px;
    border-radius: 16px;
    background: #111827; /* Darker background for status */
    box-shadow: 0 4px 12px rgba(0, 0, 0, 0.4);
    font-size: 1rem;
    font-weight: 500;
    display: flex;
    align-items: center;
    gap: 8px;
    min-width: 250px;
  }
  /* Specific styling for the command bar */
  #commandStatus {
    margin-bottom: 30px; /* Separator before controller */
    background: #252e3d;
    color: #fcd34d; /* Amber for current command */
  }
  #cmdText {
    font-weight: 700;
    color: #fcd34d;
  }

  .status-dot {
    width: 12px;
    height: 12px;
    border-radius: 50%;
    transition: background-color 0.5s;
  }
  .online { background-color: #10b981; } /* Green 500 */
  .offline { background-color: #ef4444; } /* Red 500 */

  /* Controller Layout */
  .controller {
    display: flex;
    flex-direction: column;
    align-items: center;
    gap: 15px; /* Spacing between rows */
    width: 100%;
    max-width: 350px;
    padding: 20px;
    border-radius: 20px;
    background: #1f2937; /* Slightly lighter than body for contrast */
    box-shadow: 0 10px 25px rgba(0, 0, 0, 0.5);
  }
  .row {
    display: flex;
    gap: 15px; /* Spacing between buttons in a row */
    width: 100%;
    justify-content: center;
  }
  button {
    width: 80px; height: 80px;
    border: none; 
    border-radius: 15px; /* Rounded square buttons */
    font-size: 2rem;
    font-weight: bold;
    color: #f9fafb;
    background: #374151; /* Gray 700 */
    box-shadow: 0 4px #1f2937; /* Shadow for a lifted effect */
    transition: transform 0.1s, background 0.2s, box-shadow 0.1s;
    user-select: none; /* Prevent text selection on tap */
    flex-shrink: 0;
  }
  /* Primary Action: STOP button */
  .stop-btn {
    background: #dc2626; /* Red 600 */
    box-shadow: 0 4px #991b1b;
    font-size: 1.5rem;
  }

  /* Interaction States */
  button:active {
    background: #3b82f6; /* Blue 500 on press */
    transform: translateY(2px);
    box-shadow: 0 2px #1e40af;
    color: #fff;
  }
  .stop-btn:active {
    background: #f87171; /* Red 400 on press */
    box-shadow: 0 2px #b91c1c;
  }
  
  /* Responsive Adjustments for smaller screens */
  @media (max-width: 400px) {
    .controller { max-width: 95%; padding: 15px; }
    .status-bar { font-size: 0.9rem; min-width: 200px; }
    button { width: 65px; height: 65px; font-size: 1.8rem; }
    .stop-btn { font-size: 1.2rem; }
  }
</style>
</head>
<body>
  <h2>Autonomous Vehicle Control</h2>
  
  <div class='status-bar' id='wifiStatus'>
    <div class='status-dot' id='statusDot'></div>
    <span id='statusText'>Status: Checking...</span>
  </div>

  <div class='status-bar' id='commandStatus'>
    Current Command: <span id='cmdText'>STOP</span>
  </div>

  <div class='controller'>
    <div class='row'>
      <button ontouchstart="move('forward')" ontouchend="move('stop')" 
              onmousedown="move('forward')" onmouseup="move('stop')">&#9650;</button> <!-- Up Triangle -->
    </div>

    <div class='row'>
      <button ontouchstart="move('left')" ontouchend="move('stop')" 
              onmousedown="move('left')" onmouseup="move('stop')">&#9664;</button> <!-- Left Triangle -->

      <button ontouchstart="move('stop')" onmousedown="move('stop')" class='stop-btn'>STOP</button>

      <button ontouchstart="move('right')" ontouchend="move('stop')" 
              onmousedown="move('right')" onmouseup="move('stop')">&#9654;</button> <!-- Right Triangle -->
    </div>

    <div class='row'>
      <button ontouchstart="move('backward')" ontouchend="move('stop')" 
              onmousedown="move('backward')" onmouseup="move('stop')">&#9660;</button> <!-- Down Triangle -->
    </div>
  </div>

<script>
// Function to send movement command to the ESP32
function move(cmd) {
  // Update the on-screen command status immediately for better feedback
  document.getElementById('cmdText').innerText = cmd.toUpperCase();

  // The fetch request is asynchronous, which prevents it from blocking 
  // the main thread and helps maintain smooth user interaction.
  fetch('/' + cmd).catch(err => console.error('Command Error:', err));
}

// Function to update the Wi-Fi status display
function updateStatus(statusText) {
  const statusDot = document.getElementById('statusDot');
  const statusSpan = document.getElementById('statusText');
  
  const isConnected = statusText.includes('Connected');

  statusDot.classList.toggle('online', isConnected);
  statusDot.classList.toggle('offline', !isConnected);
  
  statusSpan.innerText = isConnected 
    ? 'Status: Connected (Online)' 
    : 'Status: Disconnected (Offline)';
  
  console.log('Wi-Fi Status:', isConnected ? 'Online' : 'Offline');
}

// Check Wi-Fi status every 1.5 seconds for smoother indication
setInterval(() => {
  fetch('/status')
  .then(res => {
    // Check if the response is OK (200) before processing
    if (!res.ok) throw new Error('Network response was not ok');
    return res.text();
  })
  .then(txt => {
    updateStatus(txt);
  })
  .catch(err => {
    console.error('Failed to fetch status:', err);
    // Set status to disconnected if the fetch fails
    updateStatus('Disconnected'); 
  });
}, 1500); // 1500ms interval

// Initial status check on load
document.addEventListener('DOMContentLoaded', () => {
    // Run the check immediately to set the initial state
    fetch('/status')
    .then(res => res.text())
    .then(updateStatus)
    .catch(() => updateStatus('Disconnected'));
});

// Prevent long-press context menu on touch devices
document.addEventListener('contextmenu', event => event.preventDefault());
</script>
</body>
</html>
)rawliteral";

  return html;
}

// ===== Handle Routes (No Change) =====
void handleRoot() {
  server.send(200, "text/html", controlPage());
}

void setup() {
  Serial.begin(115200);

  // Motor Pins
  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);
  stopCar();

  // Connect WiFi
  Serial.println("Connecting to WiFi...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(400);
    Serial.print(".");
  }
  Serial.println("\nConnected!");
  Serial.print("Control Page: http://");
  Serial.println(WiFi.localIP());

  // Routes
  server.on("/", handleRoot);
  server.on("/forward", [](){ moveForward(); server.send(200, "text/plain", "Moving Forward"); });
  server.on("/backward", [](){ moveBackward(); server.send(200, "text/plain", "Moving Backward"); });
  server.on("/left", [](){ turnLeft(); server.send(200, "text/plain", "Turning Left"); });
  server.on("/right", [](){ turnRight(); server.send(200, "text/plain", "Turning Right"); });
  server.on("/stop", [](){ stopCar(); server.send(200, "text/plain", "Stopped"); });
  server.on("/status", [](){
    if (WiFi.status() == WL_CONNECTED)
      server.send(200, "text/plain", "Connected");
    else
      server.send(200, "text/plain", "Disconnected");
  });

  server.begin();
  Serial.println("Web Server Started");
}

void loop() {
  server.handleClient();
}
