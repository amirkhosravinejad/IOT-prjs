#include <SoftwareSerial.h>
SoftwareSerial sim800l(0, 1);// RX=0 and TX=1

int isActivated = 0;
const int Buttonpin = 2;
const int RED = 12;
const int GREEN = 13;
const int Vibration = 7;
const int YELLOW = 4;
const int Buzzer = 8;

void setup() {
  sim800l.begin(9600); // Setting the baud rate of GSM Module 
  Serial.begin(9600); // Setting the baud rate of Serial Monitor (Arduino)
  pinMode(GREEN, OUTPUT);
  pinMode(RED, OUTPUT);
  pinMode(YELLOW, OUTPUT);
  pinMode(Buzzer, OUTPUT);

  pinMode(Vibration, INPUT);
  pinMode(Buttonpin, INPUT_PULLUP);
}

void loop() {
  // if button pressed, depends on the previous state of
  // security system, we should turn on/off green/red LEDs.
  if (digitalRead(Buttonpin) == LOW){
    if (!isActivated) {
      // activate the security system, the green led should be turned on
      digitalWrite(GREEN, HIGH);
      delay(20);
      digitalWrite(RED, LOW);
    }
    else {
      // deactivate the security system, the red led should be turned on
      digitalWrite(RED, HIGH);
      delay(20);
      digitalWrite(GREEN, LOW);
    }
    delay(200);
    // change the activation mode
    isActivated = 1 - isActivated;
    // if (isActivated && digitalRead(Vibration) == HIGH)
    //   digitalWrite(YELLOW, HIGH);
  }
  if (isActivated && digitalRead(Vibration) == HIGH){
    digitalWrite(YELLOW, HIGH);
    delay(100);
    digitalWrite(Buzzer, HIGH);
    sendSMS();
  }
  if (!isActivated){
    digitalWrite(YELLOW, LOW);
    delay(100);
    digitalWrite(Buzzer, LOW);
  }
      
  if (sim800l.available())
    //Displays on the serial monitor if there's a communication from the module
    Serial.write(sim800l.read());
  delay(100); 
}

void sendSMS(){
  Serial.println("Sending SMS...");               //Show this message on serial monitor
  sim800l.print("AT+CMGF=1\r");                   //Set the module to SMS mode
  delay(10);
  // sim800l.print("AT+CSCA=\"+98\"");
  // delay(10);
  sim800l.print("AT+CMGS=\"+989912530779\"\r");  //Your phone number don't forget to include your country code, example +212123456789"
  delay(50);
  sim800l.print("SIM800l is working");       //This is the text to send to the phone number, don't make it too long or you have to modify the SoftwareSerial buffer
  delay(50);
  // Send Ctrl+Z to indicate the end of the message
  sim800l.write(0x1A);
  delay(50);
  sim800l.println();
  Serial.println("Text Sent.");
  delay(50);
}