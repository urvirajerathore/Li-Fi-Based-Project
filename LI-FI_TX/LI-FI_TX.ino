/* * NODE A: Li-Fi Transmitter (Isolated) + OLED Display
 * Hardware: GPIO 17 -> 220 Ohm -> IRLZ44N Gate -> Raw Laser
 * OLED Wiring: SDA -> GPIO 21 | SCL -> GPIO 22 | VCC -> 3.3V (or 5V)
 * Power: Independent 5.4V supply (Grounds NOT shared with Node B)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BAUD_RATE 1200
#define TX_PIN 17

// --- OLED SETTINGS ---
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

long packetCounter = 1;

void setup() {
  // Initialize USB Serial Monitor for debugging
  Serial.begin(115200);
  delay(1000);

  // Force start the I2C bus for the OLED
  Wire.begin(21, 22);

  // Initialize OLED
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("OLED not found. Continuing headless..."));
  } else {
    display.clearDisplay();
    display.setTextSize(1);
    display.setTextColor(SSD1306_WHITE);
    display.setCursor(0, 20);
    display.println("NODE A: TX Booting...");
    display.display();
    delay(1000);
  }
  
  // Initialize Laser UART (Invert = false for IRLZ44N)
  Serial2.begin(BAUD_RATE, SERIAL_8N1, 16, TX_PIN, false);
  
  Serial.println("==================================");
  Serial.println("   NODE A: TRANSMITTER ACTIVE     ");
  Serial.println("==================================");
}

void loop() {
  // Create a tracking packet. Adding a number helps you see if any packets get lost in the air.
  String dataPacket = "<CTAE_LINK_ACTIVE | Packet: " + String(packetCounter) + ">\n";
  
  // Fire the laser!
  Serial2.print(dataPacket);
  
  // Print to the laptop screen so you know what was sent
  Serial.print("[SENDING OUT] -> ");
  Serial.print(dataPacket);

  // Update the OLED Screen
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  
  display.setCursor(0, 0);
  display.println("--- CTAE TX NODE ---");
  
  display.setCursor(0, 16);
  display.println("Status: FIRING LASER");
  
  display.setCursor(0, 32);
  display.println("Transmitting:");
  
  display.setCursor(0, 48);
  display.setTextSize(2); // Make the packet number big and readable!
  display.print("#");
  display.println(packetCounter);
  
  display.display();
  
  packetCounter++;
  delay(1500); // Wait 1.5 seconds before sending the next one
}