#include <WiFiNINA.h> // Changed for Uno WiFi Rev 2
#include <WiFiUdp.h>
#include <DHT20.h>

DHT20 DHT;
uint8_t count = 0;

// WiFi credentials
char ssid[] = "Deer Meadows Stalker";
char pass[] = "WdsMy2Mg3M";

// Hub (Server) settings
// !!! YOU MUST SET THIS TO YOUR HUB'S IP ADDRESS !!!
IPAddress hubIP(192, 168, 50, 246); // <-- SET THIS
unsigned int hubPort = 4210;         // Port the hub listens on

// Garage (Client) settings
WiFiUDP Udp; // Use the standard WiFiUDP class
unsigned int localUdpPort = 4211; // Port this garage device listens on
char packetBuffer[255];           // Buffer for incoming settings

// Timer for sending UDP packets
unsigned long lastSendTime = 0;
const unsigned long sendInterval = 30000; // Send temp every 30 seconds

// Timer for WiFi reconnect check
unsigned long lastWifiCheck = 0;
const unsigned long wifiCheckInterval = 300000; // 5 minutes in ms

// Thermostat settings
int off_time = 45;
int on_time = 30;
bool flag = false;
float temp_set_point = 12;
float temp = 20.0;
const float DEAD_BAND = 0.3; // Deadband for hysteresis

#define RELAY1 6

unsigned long lastToggleTime;  // Capture the time of the last PWM switch
unsigned long currentInterval; // Current PWM OFF or ON interval

void setup() {
  Serial.begin(115200);
  Wire.begin();
  DHT.begin(); //  pins A4(SDA) A5 (SCL)

  pinMode(RELAY1, OUTPUT);
  digitalWrite(RELAY1, LOW); // Start OFF

  WiFi.begin(ssid, pass);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  Udp.begin(localUdpPort); // Start listening for reply packets
}

void loop() {
  unsigned long currentMillis = millis();

// 1. READ DHT SENSOR (non-blocking)
  if (currentMillis - DHT.lastRead() >= 5000) {
    int status = DHT.read(); // Read sensor and get status

    // Check if the read was successful
    if (status == DHT20_OK) {
      temp = DHT.getTemperature(); // Read was good, update the global temp
    } else {
      // Read failed, set to a high, safe temperature to force heat OFF
      Serial.print("DHT20 Read FAILED! Status: ");
      Serial.println(status);
      temp = 99.0; 
    }

    // (Optional) Serial printing for debug
    count++;
    if ((count % 10) == 0) {
      count = 0;
      Serial.print("DHT20 Temp: ");
      Serial.println(temp, 1);
    }
  }

  // 2. SEND TEMPERATURE VIA UDP (non-blocking)
  if (currentMillis - lastSendTime >= sendInterval) {
    lastSendTime = currentMillis;

    // Send temperature as a string
    String tempMessage = String(temp);
    Udp.beginPacket(hubIP, hubPort);
    Udp.print(tempMessage);
    Udp.endPacket();
  }

  // 3. LISTEN FOR SETTINGS VIA UDP (non-blocking)
  int packetSize = Udp.parsePacket();
  if (packetSize) {
    int len = Udp.read(packetBuffer, 255);
    if (len > 0) {
      packetBuffer[len] = 0; // Null-terminate the string
    }
    Serial.print("Received settings from hub: ");
    Serial.println(packetBuffer);

    // Parse the incoming string: "setpoint,off_time,on_time"
    String incoming = String(packetBuffer);
    int firstComma = incoming.indexOf(',');
    int secondComma = incoming.indexOf(',', firstComma + 1);

    if (firstComma > 0 && secondComma > 0) {
      temp_set_point = incoming.substring(0, firstComma).toFloat();
      off_time = incoming.substring(firstComma + 1, secondComma).toInt();
      on_time = incoming.substring(secondComma + 1).toInt();

      Serial.print("New Setpoint: ");
      Serial.println(temp_set_point);
      Serial.println(off_time);
      Serial.println(on_time);
    }
  }

  // 4. RELAY LOGIC (with Deadband)
  unsigned long off_time_ms = off_time * 60000UL; // Convert off_time to milliseconds
  unsigned long on_time_ms = on_time * 60000UL;  // Convert on_time to milliseconds

  // If temperature is below the turn-on threshold and relay is off
  if ((temp < (temp_set_point - DEAD_BAND)) && (!flag)) {
    digitalWrite(RELAY1, HIGH); // Turn relay ON
    flag = true;
    currentInterval = on_time_ms;     // Set run time ON
    lastToggleTime = currentMillis; // Capture the ON Start
    Serial.println("Heat On Timer Run");
  } else {
    // If temperature is above the turn-off threshold and relay is on
    if ((temp > (temp_set_point + DEAD_BAND)) && flag) {
      digitalWrite(RELAY1, LOW); // Turn relay OFF
      flag = false;
      Serial.println("Heat Off");
    }

    // If relay is running, toggle it periodically (PWM-style)
    if (flag && (currentMillis - lastToggleTime >= currentInterval)) {
      digitalWrite(RELAY1, !digitalRead(RELAY1)); // Toggle relay
      lastToggleTime = currentMillis;
      
      // Update next interval based on new relay state
      if (digitalRead(RELAY1) == HIGH) {
        currentInterval = on_time_ms;
      } else {
        currentInterval = off_time_ms;
      }
      Serial.println("Heat Toggle");
    }
  }
  // 5. WIFI RECONNECT CHECK (non-blocking)
  if (currentMillis - lastWifiCheck > wifiCheckInterval) {
    lastWifiCheck = currentMillis;
    if (WiFi.status() != WL_CONNECTED) {
      Serial.println("Garage WiFi disconnected. Attempting to reconnect...");
      WiFi.begin(ssid, pass);
    }
  }
}