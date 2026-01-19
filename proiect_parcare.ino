#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <Servo.h>

LiquidCrystal_I2C lcd(0x27, 16, 2);//adresa,col,rand

Servo myservo;

const int IR1 = 2;     //activ pe LOW  
const int IR2 = 3;       
const int SERVO_PIN = 4; 

#define TRIG_PIN 7
#define ECHO_PIN 8
#define LED_GREEN 9  //verde-liber
#define LED_RED 10   //rosu=ocupat


const int THRESHOLD_CM = 8;

#define BUTTON_PIN 6
#define LIGHT_PIN 11

bool lightState = false;        // OFF la start
bool lastButtonState = HIGH;  //neapasat


int totalSlots = 4;
int availableSlots = totalSlots;

bool flag1 = false;
bool flag2 = false;


long readDistanceCM() {
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  long duration = pulseIn(ECHO_PIN, HIGH, 25000);
  if (duration == 0) return 999;

  long distance = duration * 0.0343 / 2; //(conversia timp->distanta)
  return distance;
}

void updateSpotLEDs() {
  long distance = readDistanceCM();

  Serial.print("Distanta: ");
  Serial.print(distance);
  Serial.println(" cm");

  if (distance < THRESHOLD_CM) { // ocupat
    digitalWrite(LED_RED, HIGH);
    digitalWrite(LED_GREEN, LOW);
  } else { // liber
    digitalWrite(LED_RED, LOW);
    digitalWrite(LED_GREEN, HIGH);
  }
}


void updateStreetLightButton() {
  bool buttonState = digitalRead(BUTTON_PIN);

  if (lastButtonState == HIGH && buttonState == LOW) {
    lightState = !lightState;
    digitalWrite(LIGHT_PIN, lightState ? HIGH : LOW);
    delay(200); 
  }

  lastButtonState = buttonState;
}


void openGate() {
  myservo.write(0);
  delay(1000);
}

void closeGate() {
  myservo.write(100);
  delay(1000);
}

void displayParkingFull() {
  lcd.setCursor(0, 0);
  lcd.print("    SORRY :(    ");
  lcd.setCursor(0, 1);
  lcd.print("  Parking Full  ");
  delay(3000);
  lcd.clear();
}

void displaySlots() {
  lcd.setCursor(0, 0);
  lcd.print("    WELCOME!    ");
  lcd.setCursor(0, 1);
  lcd.print("Slot Left: ");
  lcd.print(availableSlots);
  lcd.print("  ");
}

void setup() {
  Serial.begin(9600);

  lcd.begin();
  lcd.backlight();

  pinMode(IR1, INPUT);
  pinMode(IR2, INPUT);

  myservo.attach(SERVO_PIN);
  myservo.write(100); // bariera inchisa

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_RED, OUTPUT);

  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(LIGHT_PIN, OUTPUT);
  digitalWrite(LIGHT_PIN, LOW); 


  lcd.setCursor(0, 0);
  lcd.print("     ARDUINO    ");
  lcd.setCursor(0, 1);
  lcd.print(" PARKING SYSTEM ");
  delay(2000);
  lcd.clear();
}

void loop() {
  updateStreetLightButton();

  updateSpotLEDs();

  if (digitalRead(IR1) == LOW && !flag1) {
    if (availableSlots > 0) {
      flag1 = true;
      if (!flag2) {
        openGate();
        availableSlots--;
      }
    } else {
      displayParkingFull();
    }
  }

  if (digitalRead(IR2) == LOW && !flag2) {
    flag2 = true;
    if (!flag1) {
      openGate();
      if (availableSlots < totalSlots) {
        availableSlots++;
      }
    }
  }

  if (flag1 && flag2) {
    delay(1000);
    closeGate();
    flag1 = false;
    flag2 = false;
  }

  displaySlots();

  delay(150);
}
