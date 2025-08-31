#include <Keypad.h>

// byte myArray[3]; // Declaring a byte array of array size 3
#define BUZZER 5
#define SNOOZE 2
#define STOP 4

unsigned char byteArray[4];
// int16_t bigNum = 800; // 16 bit integer to be sent
const uint8_t ROWS = 4;
const uint8_t COLS = 4;
char keys[ROWS][COLS] = {
  { '7', '8', '9', '/' },
  { '4', '5', '6', '*' },
  { '1', '2', '3', '-' },
  { '#', '0', '=', '+' }
};
uint8_t colPins[ROWS] = { 9, 8, 7, 6 }; 
uint8_t rowPins[COLS] = { 13, 12, 11, 10 }; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

int alarm_number = 0;

void setup() {
  Serial.begin(9600); // Setting baud rate to 9600
  pinMode(BUZZER, OUTPUT);
  pinMode(SNOOZE, INPUT_PULLUP);
  pinMode(STOP, INPUT_PULLUP);
}

void intToByteArray(int value, unsigned char *byteArray) {
    byteArray[0] = (value >> 24) & 0xFF;
    byteArray[1] = (value >> 16) & 0xFF;
    byteArray[2] = (value >> 8) & 0xFF;
    byteArray[3] = value & 0xFF;
}

void check_for_stop_snooze() {
  // if Snooze button is pressed, delay for 5 seconds and then buzzer starts again
  if (digitalRead(SNOOZE) == LOW){
    digitalWrite(BUZZER, LOW);
    delay(2500);
    digitalWrite(BUZZER, HIGH);
  }
  // if Stop button is pressed, buzzer should be turned off
  if (digitalRead(STOP) == LOW){
    digitalWrite(BUZZER, LOW);
  }  
}

void loop(){ 
  // myArray[0] = 0x44; // array first position or index position [0] filled by address 
  // myArray[1] = (bigNum >> 8)&0xFF; // storing first byte 
  // myArray[2] = bigNum & 0xFF; // storing second byte
  // Serial.write(myArray, 3); // sending array which will go byte by byte in sequence
  char key = keypad.getKey();
  if (key) {
    digitalWrite(BUZZER, LOW);
    if (key <= '9' && key >= '0')
      alarm_number = alarm_number * 10 + (key - '0');
    // '#' is the key used for confirming alarm number and send it to alert node
    if (key == '#'){
      intToByteArray(alarm_number, byteArray);
      alarm_number = 0;
      Serial.write(byteArray, 4);
      delay(300);
    }
  
  }
  
  if (Serial.available() > 0) {
    char c = (char) (Serial.read());
    if (c == 'b'){
      digitalWrite(BUZZER, HIGH);
      delay(800);
      check_for_stop_snooze();
    }
      
  }
}
