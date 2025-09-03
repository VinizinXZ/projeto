#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <Wire.h>
#include <Servo.h>
#include <OneWire.h>
#include <DallasTemperature.h>

// pinto grosso fino 


LiquidCrystal_I2C lcd(0x27, 16, 2);
byte grau[8] = {
  B00001100,
  B00010010,
  B00010010,
  B00001100,
  B00000000,
  B00000000,
  B00000000,
  B00000000};
int v = 0;

#define DHTPIN 2
#define DHTTYPE DHT22
DHT dht(DHTPIN, DHTTYPE);

// Sensor DS18B20
#define ONE_WIRE_BUS 5  // pino de dados do DS18B20
OneWire oneWire(ONE_WIRE_BUS);
DallasTemperature sensors(&oneWire);


// Exaustor com driver L9110
#define IN1 6
#define IN2 7

#define buzzer 3

Servo meuservo;
int pos = 0;

bool mensagemInicial = true;

void setup() {
  meuservo.attach(9);
  Serial.begin(9600);

  lcd.init();
  lcd.backlight();
  lcd.createChar(0, grau);

  dht.begin();
  sensors.begin();

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(buzzer, OUTPUT);
}

void loop() {
  float t = dht.readTemperature();
  float h = dht.readHumidity();

  sensors.requestTemperatures();
  float t2 = sensors.getTempCByIndex(0); // Leitura do DS18B20

  // Exibe mensagem inicial uma única vez
  if (mensagemInicial) {
    lcd.setCursor(2, 0);
    lcd.print("Automacao de");
    lcd.setCursor(5, 1);
    lcd.print("Aviario");
    delay(2000);
    lcd.clear();
    meuservo.write(0); // Fecha cortina
    mensagemInicial = false;
  }

  lcd.setCursor(0, 0);
  lcd.print("Temp: ");
  lcd.setCursor(10, 0);
  lcd.print(t, 1);
  lcd.write(byte(0));
  lcd.print("C");

  lcd.setCursor(0, 1);
  lcd.print("DS18: ");
  lcd.setCursor(10, 1);
  lcd.print(t2, 1);
  lcd.write(byte(0));
  lcd.print("C");

  // Temperatura alta (qualquer sensor acima de 24 ºC)
  if (t > 24 || t2 > 24) {
    lcd.clear();
    lcd.setCursor(6, 0);
    lcd.print("Alta");
    lcd.setCursor(3, 1);
    lcd.print("Temperatura");

    tone(buzzer, 1000, 500);
    digitalWrite(IN1, HIGH);
    digitalWrite(IN2, LOW); // Liga o exaustor

    meuservo.write(90); // Abre cortinas
    delay(2000);
    lcd.clear();
  }

  // Temperatura baixa (qualquer sensor abaixo de 17 ºC)
  else if (t < 17 || t2 > 24) {
    lcd.clear();
    lcd.setCursor(6, 0);
    lcd.print("Baixa");
    lcd.setCursor(3, 1);
    lcd.print("Temperatura");

    tone(buzzer, 270, 500);
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW); // Exaustor desligado

    meuservo.write(0); // Fecha cortinas
    delay(2000);
    lcd.clear();
  }

  // Exaustor e cortina desligados se tudo estiver normal
  else {
    digitalWrite(IN1, LOW);
    digitalWrite(IN2, LOW);
    meuservo.write(0);
    noTone(buzzer);
  }

  delay(1000);
}
