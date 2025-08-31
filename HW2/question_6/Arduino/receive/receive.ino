#include <LiquidCrystal.h>
#include <stdlib.h>
LiquidCrystal lcd( 12, 11, 5, 4, 3, 2);

unsigned char byteArray [5];
int16_t bigNum = 0;                              // declaring 16 bit variable bigNum on receiving side
int a,b;                                         // declaring 8 bit variables to store received bytes

void setup(){
  lcd.begin(16,2);                               // lcd begin 16x2 config
  Serial.begin(9600);                            // baud rate set same as transmitter side
}

void stringToByteArray(const char *str, unsigned char *byteArray, size_t length) {
  // Copy the string to the byte array
  strncpy((char *)byteArray, str, length);
}

void send_ack() {
  const char *inputString;
  int temp = rand() % 2;
  if (temp == 0) 
    inputString = "Hello";
  else
    inputString = "Hi   ";

  size_t length = strlen(inputString) + 1; // Include the null terminator

  // Allocate a byte array to hold the string
  unsigned char byteArray_send[length];

  // Convert string to byte array
  stringToByteArray(inputString, byteArray_send, length);
  Serial.write(byteArray_send, length); 
}

void byteArrayToString(const unsigned char *byteArray, size_t length) {
    
  // Create a string by copying the byte array
  char str[length + 1]; // Include space for the null terminator
  strncpy(str, (const char *)byteArray, length);
  str[length] = '\0'; // Null-terminate the string

  lcd.print(strcat(str, " rec"));
  delay(500);
  lcd.clear();
}

void loop() {
  if (Serial.available()) {
    Serial.readBytes(byteArray, 5);
    size_t length = sizeof(byteArray) / sizeof(byteArray[0]);
    
    // Convert byte array to string and print
    byteArrayToString(byteArray, length);
    delay(500);
    send_ack();
  }
  
}
