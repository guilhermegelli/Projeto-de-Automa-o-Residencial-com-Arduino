#include <DHT.h>

#define DHTPIN 6
#define DHTTYPE DHT22

DHT dht(DHTPIN, DHTTYPE);

// Pinos
const int pirPin = 2;
const int ledPin = 3;
const int buzzerPin = 4;
const int relePin = 5;
const int ldrPin = A0;

// Variáveis
int movimento = 0;
int luminosidade = 0;
float temperatura = 0;

void setup() {

  pinMode(pirPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  pinMode(relePin, OUTPUT);

  Serial.begin(9600);

  dht.begin();

  Serial.println("Sistema Inteligente Inicializado");
}

void loop() {

  // Leitura sensores
  movimento = digitalRead(pirPin);
  luminosidade = analogRead(ldrPin);
  temperatura = dht.readTemperature();

  // Mostrar no monitor serial
  Serial.println("====== MONITORAMENTO ======");

  Serial.print("Movimento: ");
  Serial.println(movimento);

  Serial.print("Luminosidade: ");
  Serial.println(luminosidade);

  Serial.print("Temperatura: ");
  Serial.println(temperatura);

  // Controle de iluminação automática
  if (movimento == HIGH && luminosidade < 500) {

    digitalWrite(ledPin, HIGH);

    Serial.println("Luz ligada automaticamente");

  } else {

    digitalWrite(ledPin, LOW);

    Serial.println("Luz desligada");

  }

  // Controle de temperatura
  if (temperatura > 30) {

    digitalWrite(relePin, HIGH);

    Serial.println("Ventilacao ativada");

  } else {

    digitalWrite(relePin, LOW);

    Serial.println("Ventilacao desligada");

  }

  // Alarme de presença
  if (movimento == HIGH) {

    tone(buzzerPin, 1000);

    Serial.println("Movimento detectado!");

  } else {

    noTone(buzzerPin);

  }

  Serial.println("===========================");
  delay(2000);
}
