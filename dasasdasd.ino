#include <Wire.h>
#include <math.h>

const int dacPin = 25;
const int potFreqPin = 34;   // frecuencia
const int potAmpPin = 35;    // amplitud
const int buttonPin = 27;

bool running = false;

// onda
int valorDAC = 0;
int paso = 1;
int modo = 0;
float angulo = 0;

void setup() {
  Serial.begin(115200);

  pinMode(buttonPin, INPUT_PULLUP);

  analogReadResolution(12);
  analogSetAttenuation(ADC_11db);

  Wire.begin(21, 22);
}

void loop() {

  // 🔘 BOTÓN
  static int lastBtn = HIGH;
  int btn = digitalRead(buttonPin);

  if (lastBtn == HIGH && btn == LOW) {
    if (!running) {
      running = true;
    } else {
      modo++;
      if (modo > 2) {
        modo = 0;
        running = false;
      }
    }
    delay(250);
  }
  lastBtn = btn;

  // 🎚️ POTENCIÓMETROS
  int potFreq = analogRead(potFreqPin);
  int potAmp = analogRead(potAmpPin);

  int velocidad = map(potFreq, 0, 4095, 1, 20);

  // 🔥 amplitud (0–255)
  int amplitud = map(potAmp, 0, 4095, 0, 255);

  // 🔊 GENERACIÓN DE ONDAS
  if (running) {

    if (modo == 0) {
      // 🔺 TRIANGULAR
      valorDAC += paso;
      if (valorDAC >= amplitud || valorDAC <= 0) {
        paso = -paso;
      }
    }

    else if (modo == 1) {
      // ⬛ CUADRADA
      valorDAC = (valorDAC > 0) ? 0 : amplitud;
    }

    else if (modo == 2) {
      // 🌊 SENO
      valorDAC = (sin(angulo) + 1) * (amplitud / 2);
      angulo += 0.1;
      if (angulo > 2 * PI) angulo = 0;
    }

    dacWrite(dacPin, valorDAC);

  } else {
    dacWrite(dacPin, 0);
  }

  // 📡 ADC (puedes dejarlo igual)
  int lecturaADC = analogRead(potFreqPin);

  // 🖥️ SERIAL
  Serial.print("Estado: ");
  Serial.print(running ? "ON" : "OFF");

  Serial.print(" | Modo: ");
  if (modo == 0) Serial.print("Triangular");
  else if (modo == 1) Serial.print("Cuadrada");
  else Serial.print("Seno");

  Serial.print(" | Amp: ");
  Serial.print(amplitud);

  Serial.print(" | Vel: ");
  Serial.print(velocidad);

  Serial.print(" | DAC: ");
  Serial.print(valorDAC);

  Serial.print(" | ADC: ");
  Serial.println(lecturaADC);

  delay(velocidad);
}