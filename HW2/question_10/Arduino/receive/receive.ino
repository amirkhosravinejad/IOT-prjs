#include <LiquidCrystal.h>
LiquidCrystal lcd( 12, 11, 5, 4, 3, 2);

unsigned char byteArray [4];
int16_t bigNum = 0;                              // declaring 16 bit variable bigNum on receiving side
int a,b;                                         // declaring 8 bit variables to store received bytes

void setup(){
  lcd.begin(16,2);                               // lcd begin 16x2 config
  Serial.begin(9600);                            // baud rate set same as transmitter side
}

int byteArrayToInt(unsigned char *byteArray) {
    int value = 0;

    value |= (byteArray[0] << 24);
    value |= (byteArray[1] << 16);
    value |= (byteArray[2] << 8);
    value |= byteArray[3];

    return value;
}

void count_down_alarm(int alarm_number) {
  while (alarm_number) {
    lcd.print(alarm_number);
    delay(500);
    lcd.clear();
    alarm_number --;  
  }
  // means buzzer should start
  Serial.write((unsigned char) 'b');
}

void loop() {
  
  if (Serial.available()) {
    Serial.readBytes(byteArray, 4);
    int alarm_number = byteArrayToInt(byteArray);
    count_down_alarm(alarm_number);
  }
  
}
