#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);
const int trigPin = 9;      
const int echoPin = 8;     
const int relayPin = 7;     
const int lowLevelThreshold = 5;  
const int highLevelThreshold = 12;
long duration;
int distance;

void setup() {
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  pinMode(relayPin, OUTPUT);
  Serial.begin(9600);
  if (!display.begin(SSD1306_SWITCHCAPVCC, 0x3C)) { 
    Serial.println(F("SSD1306 allocation failed"));
    for(;;); 
  }
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);
  digitalWrite(relayPin, LOW);
  display.setCursor(0, 0);
  display.println("Water Pump System");
  display.display();
  delay(2000);
  display.clearDisplay();
}

void loop() {
  distance = getDistance();
  Serial.print("Water Level: ");
  Serial.print(distance);
  Serial.println(" cm");
  display.clearDisplay();
  display.setTextSize(1);
  display.setCursor(0, 0);
  display.println("Water Level:");
  display.setTextSize(2);
  display.setCursor(0, 20);
  display.print(distance);
  display.print(" cm");
  display.setTextSize(1);
  display.setCursor(0, 50);
  if (distance > highLevelThreshold) {
    digitalWrite(relayPin, LOW);
    display.println("Motor OFF");
    Serial.println("Motor OFF - Water level high");
  } 
  else if (distance < lowLevelThreshold) {
    digitalWrite(relayPin, HIGH);
    display.println("Motor ON");
    Serial.println("Motor ON - Water level low");
  } else {
    display.println("Motor Stable");
    Serial.println("Motor Stable - Level OK");
  }

  display.display();
  delay(1000);
}

int getDistance() {
  
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  duration = pulseIn(echoPin, HIGH);
  distance = duration * 0.034 / 2;  
  return distance;
}

