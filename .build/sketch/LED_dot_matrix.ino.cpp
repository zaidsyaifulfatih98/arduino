#include <Arduino.h>
#line 1 "D:\\Arduino Uno\\File_Arduino\\LED_dot_matrix\\LED_dot_matrix.ino"
#include <MD_Parola.h>
#include <MD_MAX72xx.h>
#include <SPI.h>

#define HARDWARE_TYPE MD_MAX72XX::FC16_HW
#define MAX_DEVICES 4
#define CLK_PIN   18 
#define DATA_PIN  23 
#define CS_PIN    5

MD_Parola P = MD_Parola(HARDWARE_TYPE, DATA_PIN, CLK_PIN, CS_PIN, MAX_DEVICES);

char displayBuffer[128] = "Siap menerima teks...";
char inputBuffer[128];
uint8_t inputIndex = 0;
bool newText = false;

#line 18 "D:\\Arduino Uno\\File_Arduino\\LED_dot_matrix\\LED_dot_matrix.ino"
void setup();
#line 24 "D:\\Arduino Uno\\File_Arduino\\LED_dot_matrix\\LED_dot_matrix.ino"
void loop();
#line 18 "D:\\Arduino Uno\\File_Arduino\\LED_dot_matrix\\LED_dot_matrix.ino"
void setup() {
  Serial.begin(9600);
  P.begin();
  P.displayText(displayBuffer, PA_CENTER, 200, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
}

void loop() {
  // Baca teks dari Serial hingga newline
  while (Serial.available()) {
    char c = Serial.read();
    if (c == '\n') {
      inputBuffer[inputIndex] = '\0';
      if (inputIndex > 0) {
        strncpy(displayBuffer, inputBuffer, sizeof(displayBuffer) - 1);
        displayBuffer[sizeof(displayBuffer) - 1] = '\0';
        newText = true;
      }
      inputIndex = 0;
    } else if (inputIndex < sizeof(inputBuffer) - 1) {
      inputBuffer[inputIndex++] = c;
    }
  }

  if (newText) {
    P.displayReset();
    P.displayText(displayBuffer, PA_CENTER, 200, 0, PA_SCROLL_LEFT, PA_SCROLL_LEFT);
    newText = false;
  }

  P.displayAnimate();
}
