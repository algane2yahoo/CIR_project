#include <WiFi.h>           // If using WiFi SMS service (like Twilio)
#include <DHT.h>
#include <LiquidCrystal_I2C.h>

// ----- DHT Sensor -----
#define DHTPIN 21           // GPIO for DHT11
#define DHTTYPE DHT11
DHT dht(DHTPIN, DHTTYPE);

// ----- LCD -----
LiquidCrystal_I2C lcd(0x27, 16, 2);  // Adjust address if needed

// ----- LED -----
#define LED_PIN 2

// ----- Egg info -----
int incubationDay = 1;       // Current day of incubation
int totalDays = 21;          // Total incubation days
float temperature;

// ----- SMS setup (example using WiFi + HTTP API like Twilio) -----
const char* ssid = "YOUR_WIFI_SSID";
const char* password = "YOUR_WIFI_waykaload";

// Replace with your API details
String twilioSID = "YOUR_TWILIO_SID";
String twilioAuth = "YOUR_TWILIO_AUTH_TOKEN";
String fromNumber = "+1234567890";
String toNumber = "+0987654321";

void setup() {
Serial.begin(115200);

// Initialize DHT sensor
dht.begin();

// Initialize LCD
lcd.init();
lcd.backlight();

// Initialize LED
pinMode(LED_PIN, OUTPUT);

// Connect to WiFi
WiFi.begin(ssid, password);
Serial.print("Connecting to WiFi");
while (WiFi.status() != WL_CONNECTED) {
delay(500);
Serial.print(".");
}
Serial.println("Connected!");
}

void loop() {
// Read temperature
temperature = dht.readTemperature();

// Update LCD
lcd.clear();
lcd.setCursor(0, 0);
lcd.print("Day: "); lcd.print(incubationDay);
lcd.setCursor(0, 1);
lcd.print("Temp: "); lcd.print(temperature); lcd.print("C");

// LED indicator
if (temperature < 37.5) {
digitalWrite(LED_PIN, HIGH); // Turn on LED if cold
} else {
digitalWrite(LED_PIN, LOW);
}

// Send SMS reminder every day at a certain hour (pseudo code)
if (incubationDay % 1 == 0) {  // daily reminder
sendSMS("Rotate the eggs today!");
}

delay(60000); // Wait 1 minute before next reading
}

// ----- Function to send SMS (example using Twilio API) -----
void sendSMS(String message) {
if(WiFi.status() == WL_CONNECTED){
WiFiClient client;
if(client.connect("api.twilio.com", 443)){
String url = "/2010-04-01/Accounts/" + twilioSID + "/Messages.json";
String data = "From=" + fromNumber + "&To=" + toNumber + "&Body=" + message;

client.println("POST " + url + " HTTP/1.1");
client.println("Host: api.twilio.com");
client.println("Authorization: Basic " + base64::encode(twilioSID + ":" + twilioAuth));
client.println("Content-Type: application/x-www-form-urlencoded");
client.print("Content-Length: "); client.println(data.length());
client.println();
client.println(data);

Serial.println("SMS sent: " + message);
}
}
}
