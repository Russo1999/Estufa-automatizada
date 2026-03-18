#define pinoAnalog A0
#define pinoRele 8

void setup() {
  Serial.begin(9600);
  pinMode(pinoRele, OUTPUT);
}

void loop() {
  int Dados_sensor = analogRead(pinoAnalog);
  int Umid = map(Dados_sensor, 1023, 0, 0, 100);

  Serial.print("Sensor: ");
  Serial.print(Dados_sensor);
  Serial.print(" | Umidade: ");
  Serial.println(Umid);

  if (Umid <= 15) {
    digitalWrite(pinoRele, HIGH);
    delay(300); // Liga bomba por 300 ms
    digitalWrite(pinoRele, LOW);
  }

  delay(2000); // Espera 2s para próxima leitura
}
