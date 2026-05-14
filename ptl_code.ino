#include <LiquidCrystal_I2C.h>
#include <Wire.h>

LiquidCrystal_I2C lcd(0x27,16,2);

int fuelSensor = A0;
int buzzer = 8;

float fuelValue;
float fuelPercent;
float previousFuel = 0;

void setup() {
  
  pinMode(buzzer, OUTPUT);

  lcd.init();
  lcd.backlight();

  Serial.begin(9600);

  lcd.setCursor(0,0);
  lcd.print("Fuel Monitor");
  delay(2000);
  lcd.clear();
}

void loop() {

  fuelValue = analogRead(fuelSensor);

  // Convert sensor value to percentage
  fuelPercent = map(fuelValue, 0, 1023, 0, 100);

  // Display on LCD
  lcd.setCursor(0,0);
  lcd.print("Fuel Level:");

  lcd.setCursor(0,1);
  lcd.print(fuelPercent);
  lcd.print("%   ");

  Serial.print("Fuel: ");
  Serial.print(fuelPercent);
  Serial.println("%");

  // Low fuel alert
  if(fuelPercent < 20) {
    digitalWrite(buzzer, HIGH);

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("LOW FUEL ALERT");
    delay(1000);
  }
  else {
    digitalWrite(buzzer, LOW);
  }

  // Sudden fuel drop alert
  if((previousFuel - fuelPercent) > 15) {

    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Fuel Theft!");
    
    digitalWrite(buzzer, HIGH);
    delay(2000);
    digitalWrite(buzzer, LOW);
  }

  previousFuel = fuelPercent;

  delay(1000);
}