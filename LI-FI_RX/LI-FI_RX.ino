/* 
 * NODE B: Li-Fi Receiver + OLED Display (Isolated Demo)
 * Hardware: Photodiode -> OPA388 -> OPA350 -> GPIO 16
 * Display: 0.96" I2C OLED (SDA -> GPIO 21, SCK/SCL -> GPIO 22)
 */

#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define BAUD_RATE 1200
#define RX_PIN 16

// OLED display configuration (128x64 pixels)
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET    -1 // Reset pin # (or -1 if sharing Arduino reset pin)

// Initialize the display
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

void setup() {
  // 1. Initialize USB Serial Monitor (optional, for debugging)
  Serial.begin(115200);
  delay(1000);

  // 2. Initialize the OLED Display
  // Address 0x3C is the standard I2C address for these 0.96" modules
  if(!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) {
    Serial.println(F("OLED allocation failed"));
    for(;;); // Stop execution if screen fails
  }
  
  // Clear the screen and show a startup message
  display.clearDisplay();
  display.setTextSize(1);              // Normal 1:1 pixel scale
  display.setTextColor(SSD1306_WHITE); // Draw white text
  display.setCursor(0, 0);             // Start at top-left corner
  display.println("CTAE Li-Fi Rx Unit");
  display.println("------------------");
  display.println("Waiting for");
  display.println("optical signal...");
  display.display();                   // Push the graphics to the screen

  // 3. Initialize Sensor UART
  Serial2.begin(BAUD_RATE, SERIAL_8N1, RX_PIN, 17, false);
  
  Serial.println("==================================");
  Serial.println("  NODE B: RECEIVER & OLED ACTIVE  ");
  Serial.println("==================================");
}

void loop() {
  // Check if the optical sensor is catching light pulses
  if (Serial2.available()) {
    // Read the data until the newline character arrives
    String incomingData = Serial2.readStringUntil('\n');
    
    // Print to Laptop Serial Monitor (if connected)
    Serial.print("[RECEIVED] <- ");
    Serial.println(incomingData);

    // Update the OLED Screen
    display.clearDisplay();
    display.setCursor(0, 0);
    display.setTextSize(1);
    display.println("Signal Locked:");
    display.println("--------------");
    
    // Make the actual incoming data text larger (Size 2)
    display.setTextSize(2); 
    display.setCursor(0, 25); // Move cursor down slightly
    display.println(incomingData);
    
    // Push the updated text to the physical screen
    display.display(); 
  }
}