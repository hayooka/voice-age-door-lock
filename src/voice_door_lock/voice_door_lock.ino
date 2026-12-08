// Voice-based smart door lock (Arduino Uno)
// ENGR 132 Transforming Ideas into Innovations II, AUM, Fall 2022
// Code as shown on the project poster (docs/poster.pdf).
// Requires the arduinoFFT library, version 1.x (the 2.x API is different).

#include "arduinoFFT.h"
#include <Servo.h>

#define SAMPLES 128
#define SAMPLING_FREQUENCY 2048
arduinoFFT FFT = arduinoFFT();

unsigned int samplingPeriod;
unsigned long microSeconds;

double vReal[SAMPLES];
double vImag[SAMPLES];

Servo myservo;
int pos = 0;

void setup()
{
  Serial.begin(115200);
  samplingPeriod = round(1000000 * (1.0 / SAMPLING_FREQUENCY));
  myservo.attach(9);
}

void loop()
{
  for (int i = 0; i < SAMPLES; i++)
  {
    microSeconds = micros();
    vReal[i] = analogRead(0);
    vImag[i] = 0;

    while (micros() < (microSeconds + samplingPeriod))
    {
    }
  }
  FFT.Windowing(vReal, SAMPLES, FFT_WIN_TYP_HAMMING, FFT_FORWARD);
  FFT.Compute(vReal, vImag, SAMPLES, FFT_FORWARD);
  FFT.ComplexToMagnitude(vReal, vImag, SAMPLES);
  double peak = FFT.MajorPeak(vReal, SAMPLES, SAMPLING_FREQUENCY);
  Serial.println(peak);

  if ((peak <= 250) && (peak >= 85)) {  // adult voice range
    myservo.write(180);                 // unlock
    delay(5000);
    myservo.write(0);                   // lock again
  }
  else {
    myservo.write(0);
  }

  while (1); // do one time
}
