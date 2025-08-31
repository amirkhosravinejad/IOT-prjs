const int ldrPin = A0;  // LDR pin (analog pin)
const int ledPin = 5;   // LED pin (should be a pwm pin)
const int buzzerPin = 8;  // Buzzer pin

void setup() {
  pinMode(ldrPin, INPUT);
  pinMode(ledPin, OUTPUT);
  pinMode(buzzerPin, OUTPUT);
  Serial.begin(9600);
}

void loop() {
  // read the LDR value from the LDRpin
  int ldrValue = analogRead(ldrPin);
  Serial.print("LDR: ");
  Serial.println(ldrValue);

  delay(500);
  // mapping 10 bit value(0 - 1023) from LDR to a value from 0 - 255 to set for the LED 
  int ledBrightness = map(ldrValue, 0, 1023, 255, 0);
  Serial.print("LED: ");
  Serial.println(ledBrightness);
  // setting the value of LED using pwm and analog write function
  analogWrite(ledPin, ledBrightness); 

  // when the maximmum is detected, buzzer makes a noise for an amount of time
  if (ldrValue >= 975) {
    digitalWrite(buzzerPin, HIGH);
    delay(200);           
    digitalWrite(buzzerPin, LOW);    
  }
}
