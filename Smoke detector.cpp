#include <Wire.h>
#include <LiquidCrystal_I2C.h>

// Initialize the library with the I2C address for a 16x2 LCD
LiquidCrystal_I2C lcd(0x27, 16, 2);

// Define the pin where MQ-135 is connected
int mq135Pin = A0; // Analog input pin connected to MQ-135

// Define the pin where the buzzer is connected
int buzzerPin = 8; // Digital output pin for buzzer

// Define variables to hold the analog value
int airQualityValue;

// Define threshold values for different gases (example values)
int ammoniaThreshold = 200;
int co2Threshold = 300;
int benzeneThreshold = 350;
int smokeThreshold = 400;
int nitrogenThreshold = 450;

void setup() {
  // Start the Serial Monitor
  Serial.begin(9600);
  Serial.println("Setup Started");

  // Initialize the LCD
  lcd.begin(16, 2);
  lcd.backlight(); // Turn on the backlight

  // Set the MQ-135 pin and buzzer pin
  pinMode(mq135Pin, INPUT);
  pinMode(buzzerPin, OUTPUT);
  digitalWrite(buzzerPin, LOW); // Ensure buzzer starts off

  Serial.println("Setup Complete");
}

void loop() {
  Serial.println("Reading Sensor...");

  // Read the analog value from the MQ-135 sensor
  airQualityValue = analogRead(mq135Pin);
  Serial.print("Analog Value: ");
  Serial.println(airQualityValue);

  // Display the analog value on LCD
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Air Quality Val:");
  lcd.setCursor(0, 1);
  lcd.print(airQualityValue);
  delay(5000);

  // Check and report specific gases
  lcd.clear();
  if (airQualityValue >= nitrogenThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High NO2 Levels");
    Serial.println("High NO2 Levels Detected!");
    digitalWrite(buzzerPin, HIGH);
  } else if (airQualityValue >= smokeThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High Smoke Levels");
    Serial.println("High Smoke Levels Detected!");
    digitalWrite(buzzerPin, HIGH);
  } else if (airQualityValue >= benzeneThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High Benzene");
    Serial.println("High Benzene Levels Detected!");
    digitalWrite(buzzerPin, HIGH);
  } else if (airQualityValue >= co2Threshold) {
    lcd.setCursor(0, 0);
    lcd.print("High CO2 Levels");
    Serial.println("High CO2 Levels Detected!");
    digitalWrite(buzzerPin, HIGH);
  } else if (airQualityValue >= ammoniaThreshold) {
    lcd.setCursor(0, 0);
    lcd.print("High NH3 Levels");
    Serial.println("High NH3 Levels Detected!");
    digitalWrite(buzzerPin, HIGH);
  } else {
    lcd.setCursor(0, 0);
    lcd.print("Air Quality Safe");
    Serial.println("Air Quality is within safe limits");
    digitalWrite(buzzerPin, LOW); // Turn off buzzer
  }
  delay(5000);

  // Determine and display overall air quality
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

  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("Overall Quality:");
  lcd.setCursor(0, 1);
  lcd.print(overallAirQuality);
  Serial.print("Overall Quality: ");
  Serial.println(overallAirQuality);

  delay(5000);
}

