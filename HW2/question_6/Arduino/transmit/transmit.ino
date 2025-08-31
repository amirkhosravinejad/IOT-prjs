#include <LiquidCrystal.h>
#include <string.h>
LiquidCrystal lcd( 12, 11, 5, 4, 3, 2);

// byte myArray[3]; // Declaring a byte array of array size 3
#define BUZZER 13
#define GREEN_LED 7
#define RED_LED 8

unsigned char byteArray[4];
// int16_t bigNum = 800; // 16 bit integer to be sent

void byteArrayToString(const unsigned char *byteArray, size_t length) {
    
  // Create a string by copying the byte array
  char str[length + 1]; // Include space for the null terminator
  strncpy(str, (const char *)byteArray, length);
  str[length] = '\0'; // Null-terminate the string

  if (strcmp(str, "Hi   ")){
    digitalWrite(GREEN_LED, HIGH);
    delay(1500);
    digitalWrite(GREEN_LED, LOW);    
  }
  if (strcmp(str, "Hello")) {
    digitalWrite(RED_LED, HIGH);
    digitalWrite(BUZZER, HIGH);
  }
  // lcd.print(strcat(str, " s rec"));
  // delay(500);
  // lcd.clear();
}

void setup() {
  Serial.begin(9600); // Setting baud rate to 9600
  lcd.begin(16,2);
  pinMode(BUZZER, OUTPUT);
  pinMode(GREEN_LED, OUTPUT);
  pinMode(RED_LED, OUTPUT);
}

void stringToByteArray(const char *str, unsigned char *byteArray, size_t length) {
    // Copy the string to the byte array
  strncpy((char *)byteArray, str, length);
}

void reset() {
  digitalWrite(GREEN_LED, LOW);
  digitalWrite(RED_LED, LOW);
  digitalWrite(BUZZER, LOW);
}

void loop(){ 
  // myArray[0] = 0x44; // array first position or index position [0] filled by address 
  // myArray[1] = (bigNum >> 8)&0xFF; // storing first byte 
  // myArray[2] = bigNum & 0xFF; // storing second byte
  // Serial.write(myArray, 3); // sending array which will go byte by byte in sequence
  // char key = keypad.getKey();
  // if (key) {
  //   digitalWrite(BUZZER, LOW);
  //   if (key <= '9' && key >= '0')
  //     alarm_number = alarm_number * 10 + (key - '0');
  //   // '#' is the key used for confirming alarm number and send it to alert node
  //   if (key == '#'){
  //     intToByteArray(alarm_number, byteArray);
  //     alarm_number = 0;
  //     Serial.write(byteArray, 4);
  //     delay(300);
  //   }
  
  // }
  const char *inputString = "Hello"; // Replace this with your string
  
  size_t length = strlen(inputString) + 1; // Include the null terminator

  // Allocate a byte array to hold the string
  unsigned char byteArray[length];

  // Convert string to byte array
  stringToByteArray(inputString, byteArray, length);

  Serial.write(byteArray, length);
  // Serial.write("Hello");

  delay(500);
  reset();
  if (Serial.available()) {
    Serial.readBytes(byteArray, 5);
    size_t length = sizeof(byteArray) / sizeof(byteArray[0]);
    
    // Convert byte array to string and print
    byteArrayToString(byteArray, length);
  }  
  
}
