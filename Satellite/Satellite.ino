#include <WiFi.h>
#include <WebServer.h>
#include <DHT.h>
#include <ArduinoJson.h>

#define DHTPIN 4        // GPIO for DHT sensor
#define DHTTYPE DHT11   // DHT Type
#define MQ3_PIN 34      // Analog pin for MQ3 air quality sensor
#define WIFI_LED 2      // On-board LED for WiFi status

// WiFi credentials
const char* ssid = "Redmi Note 11 Pro+ 5G";
const char* password = "12345678";

WebServer server(80);
DHT dht(DHTPIN, DHTTYPE);

// Initialize Firebase configuration details (Mandatory, even if not used)
// Note: These variables are provided by the canvas environment.
const char* __initial_auth_token = ""; 
const char* __app_id = "default-app-id";
const char* __firebase_config = "{}";

// ===== HTML Dashboard (Responsive, Tailwind CSS, Graphs) =====
// The complete web page HTML, CSS (via Tailwind), and JavaScript (Chart.js)
// are contained within this single C++ raw string literal.
String htmlPage = R"rawliteral(
<!DOCTYPE html>
<html lang="en">
<head>
<meta name="viewport" content="width=device-width, initial-scale=1.0">
<title>ESP32 Telemetry Dashboard</title>
<script src="https://cdn.tailwindcss.com"></script>
<script src="https://cdn.jsdelivr.net/npm/chart.js"></script>
<style>
  /* Use Inter font for a modern look */
  body { font-family: 'Inter', sans-serif; }
  /* Ensure charts occupy available height */
  canvas { width: 100% !important; height: 180px !important; }
</style>
</head>
<body class="bg-gray-900 text-gray-100 p-4 min-h-screen">

  <!-- Header and Status Indicator -->
  <header class="max-w-7xl mx-auto mb-8">
    <h1 class="text-3xl font-extrabold text-teal-400 border-b-2 border-teal-600 pb-2 mb-4">
      Satellite Telemetry Console
    </h1>
    <div class="flex justify-between items-center bg-gray-800 p-3 rounded-xl shadow-lg">
      <p class="text-sm text-gray-400">Device Model: ESP32 DevKitV1 | Sensors: DHT11, MQ3</p>
      <div id="statusIndicator" class="flex items-center space-x-2">
        <div id="statusLight" class="w-3 h-3 rounded-full bg-red-600 transition-colors duration-500"></div>
        <span id="statusText" class="text-red-400 font-semibold">Disconnected</span>
      </div>
    </div>
  </header>

  <!-- Data Cards Container (Responsive Grid) -->
  <main class="grid grid-cols-1 lg:grid-cols-3 gap-6 max-w-7xl mx-auto">

    <!-- Card 1: Temperature -->
    <div class="bg-gray-800 p-6 rounded-xl shadow-2xl border-t-4 border-blue-500">
      <h2 class="text-xl font-semibold mb-2 text-blue-300">Temperature</h2>
      <p class="text-5xl font-bold mb-4 text-blue-400" id="tempValue">-- &deg;C</p>
      <canvas id="tempChart"></canvas>
    </div>

    <!-- Card 2: Humidity -->
    <div class="bg-gray-800 p-6 rounded-xl shadow-2xl border-t-4 border-green-500">
      <h2 class="text-xl font-semibold mb-2 text-green-300">Humidity</h2>
      <p class="text-5xl font-bold mb-4 text-green-400" id="humValue">-- %</p>
      <canvas id="humChart"></canvas>
    </div>

    <!-- Card 3: Air Quality (MQ3) -->
    <div class="bg-gray-800 p-6 rounded-xl shadow-2xl border-t-4 border-yellow-500">
      <h2 class="text-xl font-semibold mb-2 text-yellow-300">Air Quality (MQ3)</h2>
      <p class="text-5xl font-bold mb-4 text-yellow-400" id="airValue">-- ADC Value</p>
      <canvas id="airChart"></canvas>
    </div>

  </main>

<script>
let tempData = [], humData = [], airData = [], labels = [];
const MAX_POINTS = 12; // Display up to 12 data points (1 minute at 5s intervals)

// Configuration for Chart.js
const createChartConfig = (label, color) => ({
  type: 'line',
  data: { 
    labels, 
    datasets: [{ 
      label, 
      borderColor: color, 
      backgroundColor: color + '20', // Add slight transparency for fill
      tension: 0.3, // Smooth lines
      pointRadius: 3,
      data: [] 
    }] 
  },
  options: { 
    responsive: true,
    maintainAspectRatio: false,
    plugins: { legend: { display: false } },
    scales: { 
      y: { 
        beginAtZero: false, 
        grid: { color: 'rgba(255, 255, 255, 0.1)' }, 
        ticks: { color: '#9ca3af' }
      },
      x: {
        grid: { display: false },
        ticks: { color: '#9ca3af', maxRotation: 0, minRotation: 0 }
      }
    } 
  }
});

// Initialize charts
const tempChart = new Chart(document.getElementById('tempChart'), createChartConfig('Temperature (°C)', '#3b82f6'));
const humChart = new Chart(document.getElementById('humChart'), createChartConfig('Humidity (%)', '#10b981'));
const airChart = new Chart(document.getElementById('airChart'), createChartConfig('Air Quality (ADC)', '#f59e0b'));

function updateStatus(connected) {
  const statusLight = document.getElementById('statusLight');
  const statusText = document.getElementById('statusText');
  
  if (connected) {
    statusLight.className = "w-3 h-3 rounded-full bg-green-500 transition-colors duration-500";
    statusText.className = "text-green-400 font-semibold";
    statusText.innerText = "Live Data Stream";
  } else {
    statusLight.className = "w-3 h-3 rounded-full bg-red-600 transition-colors duration-500";
    statusText.className = "text-red-400 font-semibold";
    statusText.innerText = "Disconnected";
  }
}

async function fetchData() {
  try {
    const res = await fetch('/data');
    if (!res.ok) throw new Error('Network response was not ok');

    const json = await res.json();
    updateStatus(true); // Set status to connected

    // Update real-time values
    document.getElementById('tempValue').innerText = json.temperature.toFixed(1) + " \u00B0C";
    document.getElementById('humValue').innerText = json.humidity.toFixed(1) + " %";
    document.getElementById('airValue').innerText = json.air + " ADC Value";

    // Prepare for chart update
    const time = new Date().toLocaleTimeString('en-US', { hour12: false, second: '2-digit', minute: '2-digit' });
    
    labels.push(time);
    tempData.push(json.temperature);
    humData.push(json.humidity);
    airData.push(json.air);

    // Limit data points for scrolling effect
    if (labels.length > MAX_POINTS) { 
      labels.shift(); 
      tempData.shift(); 
      humData.shift(); 
      airData.shift(); 
    }

    // Update charts
    tempChart.data.labels = labels;
    tempChart.data.datasets[0].data = tempData;
    
    humChart.data.labels = labels;
    humChart.data.datasets[0].data = humData;
    
    airChart.data.labels = labels;
    airChart.data.datasets[0].data = airData;

    tempChart.update('none'); 
    humChart.update('none'); 
    airChart.update('none');

  } catch (error) {
    console.error("Error fetching data:", error);
    updateStatus(false); // Set status to disconnected
  }
}

// Fetch data every 5 seconds
setInterval(fetchData, 5000);
fetchData();
</script>
</body>
</html>
)rawliteral";

// ===== JSON Data API: Endpoint to fetch sensor data =====
void handleData() {
  // Read sensor values
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  // MQ3 is an analog sensor, reading raw ADC value
  int airValue = analogRead(MQ3_PIN); 

  // Check if readings are valid (DHT can return NaN)
  float safe_t = isnan(t) ? 0.0 : t;
  float safe_h = isnan(h) ? 0.0 : h;

  // Use ArduinoJson to create the JSON response
  StaticJsonDocument<200> doc;
  doc["temperature"] = safe_t;
  doc["humidity"] = safe_h;
  doc["air"] = airValue;

  String json;
  serializeJson(doc, json);
  
  // Send the JSON response
  server.send(200, "application/json", json);
}

// ===== HTML Page Handler: Serves the dashboard web page =====
void handleRoot() {
  server.send(200, "text/html", htmlPage);
}

void setup() {
  Serial.begin(115200);
  pinMode(WIFI_LED, OUTPUT);
  digitalWrite(WIFI_LED, LOW); // LED off initially

  dht.begin();
  // Note: MQ3_PIN (GPIO 34) is input only, no pinMode needed for standard analogRead on ESP32

  Serial.print("Connecting to WiFi network...");
  WiFi.begin(ssid, password);
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
    digitalWrite(WIFI_LED, !digitalRead(WIFI_LED)); // Blink LED while connecting
  }

  Serial.println("\nWiFi Connection Successful.");
  Serial.print("Device IP Address: ");
  Serial.println(WiFi.localIP());
  digitalWrite(WIFI_LED, HIGH); // LED solid on when connected

  // Define server routes
  server.on("/", handleRoot);
  server.on("/data", handleData);
  server.begin();
  Serial.println("HTTP Server Started.");
}

void loop() {
  server.handleClient();
  // Ensure LED is off if connection is lost (basic check)
  if (WiFi.status() != WL_CONNECTED) {
    digitalWrite(WIFI_LED, LOW);
  }
}
