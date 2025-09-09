#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the library with the I2C address for a 16x2 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define the pin where MQ-135 is connected
int mq135Pin = A0; // Analog input pin connected to MQ-135

// Define variables to hold the analog value
int airQualityValue;

// Define threshold values for different gases (these values are examples and need calibration for your setup)
int ammoniaThreshold = 200;
int co2Threshold = 300;
int benzeneThreshold = 350;
int smokeThreshold = 400;
int nitrogenThreshold = 450;

void setup() {
  // Start the Serial Monitor
  Serial.begin(9600);
  Serial.println("Setup Started");

  // Initialize the LCD with 16 columns and 2 rows
  lcd.begin(16, 2);
  lcd.backlight(); // Turn on the backlight

  // Initialize the MQ-135 pin as input
  pinMode(mq135Pin, INPUT);

  Serial.println("Setup Complete");
}

void loop() {
  Serial.println("Reading Sensor..."); // Debugging message

  // Read the analog value from the MQ-135 sensor
  airQualityValue = analogRead(mq135Pin);
  Serial.print("Analog Value: ");
  Serial.println(airQualityValue); // Print value to Serial Monitor

  // Clear the LCD
  lcd.clear();

  // Print the analog value to the Serial Monitor and LCD
  lcd.setCursor(0, 0);
  lcd.print("Air Quality Val:");
  lcd.setCursor(0, 1);
  lcd.print(airQualityValue);
  delay(5000); // Wait for 5 seconds before the next output

  // Check and report for specific gases
  lcd.clear();
  if (airQualityValue >= nitrogenThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High NO2 Levels");
    Serial.println("High NO2 Levels Detected!"); // Debugging message
  } else if (airQualityValue >= smokeThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High Smoke Levels");
    Serial.println("High Smoke Levels Detected!"); // Debugging message
  } else if (airQualityValue >= benzeneThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High Benzene");
    Serial.println("High Benzene Levels Detected!"); // Debugging message
  } else if (airQualityValue >= co2Threshold) {
    lcd.setCursor(0, 0);
    lcd.print("High CO2 Levels");
    Serial.println("High CO2 Levels Detected!"); // Debugging message
  } else if (airQualityValue >= ammoniaThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High NH3 Levels");
    Serial.println("High NH3 Levels Detected!"); // Debugging message
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Air Quality Safe");
    Serial.println("Air Quality is within safe limits"); // Debugging message
  }
  delay(5000); // Wait for 5 seconds before the next output

  // Determine overall air quality
  String overallAirQuality;
  if (airQualityValue < 100) {
    overallAirQuality = "Very Good";
  } else if (airQualityValue < 200) {
    overallAirQuality = "Good";
  } else if (airQualityValue < 300) {
    overallAirQuality = "Moderate";
  } else if (airQualityValue < 400) {
    overallAirQuality = "Poor";
  } else {
    overallAirQuality = "Very Poor";
  }

  // Print the overall air quality to the LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Overall Quality:");
  lcd.setCursor(0, 1);
  lcd.print(overallAirQuality);
  Serial.print("Overall Quality: ");
  Serial.println(overallAirQuality); // Print overall quality to Serial Monitor

  // Wait for 5 seconds before the next reading
  delay(5000);
}
