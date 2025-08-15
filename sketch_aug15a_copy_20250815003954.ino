#include <SoftwareSerial.h>
SoftwareSerial BT(10, 11); // RX, TX

int leds[7] = {2, 3, 4, 5, 6, 7, 8};
char command = ' ';
bool sequenceMode = false;

void setup() {
  for (int i = 0; i < 7; i++) {
    pinMode(leds[i], OUTPUT);
    digitalWrite(leds[i], LOW);
  }
  BT.begin(9600);
}

void loop() {
  if (BT.available()) {
    command = BT.read();
    sequenceMode = false;

    if (command == 'E') {
      allOff();
    }
    else if ((command >= '1' && command <= '9') || command == '0') {
      setStaticPattern(command);
    }
    else if (command >= 'A' && command <= 'D') {
      sequenceMode = true;
    }
    else if (command == 'F') {
      sequenceMode = true;
    }
  }

  if (sequenceMode) {
    runSequence(command);
  }
}

void allOff() {
  for (int i = 0; i < 7; i++) {
    digitalWrite(leds[i], LOW);
  }
}

void onLeds(const byte arr[], byte count) {
  for (byte i = 0; i < count; i++) {
    digitalWrite(leds[arr[i] - 1], HIGH);
  }
}

void setStaticPattern(char cmd) {
  allOff();
  switch (cmd) {
    case '1': { byte arr[] = {3,7}; onLeds(arr, 2); } break;
    case '2': { byte arr[] = {2,3,4,5,6}; onLeds(arr, 5); } break;
    case '3': { byte arr[] = {2,3,4,7,6}; onLeds(arr, 5); } break;
    case '4': { byte arr[] = {1,4,3,7}; onLeds(arr, 4); } break;
    case '5': { byte arr[] = {2,1,4,7,6}; onLeds(arr, 5); } break;
    case '6': { byte arr[] = {2,1,5,6,7,4}; onLeds(arr, 6); } break;
    case '7': { byte arr[] = {2,3,7}; onLeds(arr, 3); } break;
    case '8': { byte arr[] = {1,2,3,4,5,6,7}; onLeds(arr, 7); } break;
    case '9': { byte arr[] = {1,2,3,4,6,7}; onLeds(arr, 6); } break;
    case '0': { byte arr[] = {1,2,3,5,6,7}; onLeds(arr, 6); } break;
  }
}

void seqPattern(const byte arr[], byte count, int stepDelay = 300) {
  for (byte i = 0; i < count; i++) {
    allOff();
    digitalWrite(leds[arr[i] - 1], HIGH);
    delay(stepDelay);

    if (checkForNewCommand()) return;
  }
}

bool checkForNewCommand() {
  if (BT.available()) {
    char newCmd = BT.read();
    if (newCmd == 'E') { allOff(); sequenceMode = false; return true; }
    if ((newCmd >= '1' && newCmd <= '9') || newCmd == '0') { setStaticPattern(newCmd); sequenceMode = false; return true; }
    if (newCmd >= 'A' && newCmd <= 'D') { command = newCmd; return true; }
    if (newCmd == 'F') { command = newCmd; return true; }
  }
  return false;
}

void runSequence(char cmd) {
  switch (cmd) {
    case 'A': { byte arr[] = {1,4,7,6,5,4,3,2}; seqPattern(arr, 8); } break;
    case 'B': { byte arr[] = {1,2,3,7,6,5,1}; seqPattern(arr, 7); } break;
    case 'C': { byte arr[] = {2,3,4,5,6,7,4,1}; seqPattern(arr, 8); } break;
    case 'D': { byte arr[] = {1,5,6,7,3,2,1}; seqPattern(arr, 7); } break;

    case 'F':
      {
        char patterns[] = {'1','2','3','4','5','6','7','8','9','0'};
        for (byte i = 0; i < 10; i++) {
          setStaticPattern(patterns[i]);
          delay(500); // interval between patterns
          if (checkForNewCommand()) return;
        }
      }
      break;
  }
}
