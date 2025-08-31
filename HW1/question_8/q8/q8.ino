#include <Keypad.h>
const byte ROWS = 4; //four rows
const byte COLS = 4; //four columns
byte rowpoints[ROWS] = {22, 23, 24, 25};
byte colpoints[COLS] = {26, 27, 28, 29};
char keys[ROWS][COLS] = {
  {'7', '8', '9', '/'},
  {'4', '5', '6', '*'},
  {'1', '2', '3', '-'},
  {'o', '0', '=', '+'}
};
// initialize an instance of class NewKeypad
Keypad customKeypad = Keypad( makeKeymap(keys), rowpoints, colpoints, ROWS, COLS);
int number = 0;
int initialDigits = 0;
bool isTimerOn = false;
bool isLeft = true;
char customKey = 'a';

// analog pin 0
const int ldrPin = 30; 
int ldrStatus = 0;

void setup(){
    pinMode(ldrPin, INPUT);
    Serial.begin(9600);
    for (int i = 0; i < 7; i++){
      // setting left-segment outputs
      pinMode(50 - i, OUTPUT);
      // setting right-segment outputs
      pinMode(20 - i, OUTPUT);
    }
}
  
void loop(){
  // read the status of LDR sensor using digital
  ldrStatus = digitalRead(ldrPin);
  if (!ldrStatus) {
    delay(500);
    // if the brightness is below the threshold,
    // keypad and seven segments should turned off
    Serial.println("low brightness");
    // turning off the common cathode 7-segments with putting them into HIGH state
    // and also deactivate the keypad through setting all it's pins to input
    for (int i = 0; i < 7; i++){
      digitalWrite(50 - i, LOW);
      digitalWrite(20 - i, LOW);
      pinMode(22 + i, INPUT);
    }
    pinMode(29, INPUT);
    // digitalWrite(20, LOW);
    // digitalWrite(30, LOW);
  }
  else {
    // if the brightness is sufficient (above the threshold)
    Serial.println("enough brightness");
    if (isTimerOn) {
      Serial.println(number);
      int yekan = number % 10;
      Serial.println(yekan);
      isLeft = true;
      char nkey = (number / 10) + '0';
      Serial.println(nkey);
      showNumeric(nkey);
      delay(500);
      showNumeric(yekan + '0');
      countDown();
    }  
    else {
      customKey = customKeypad.getKey();
      check_entered(customKey);
    }
  }

}

void check_entered(char key) {
  if (key && digitalRead(ldrPin)){
    Serial.println(key);
    // if non-numeric key entered, the countDown timer should be started
    if (key == 'o' || key == '/' || key == '*' 
        || key == '=' || key == '+' || key == '-'){
          countDown();
    }
    else {
      // when numeric key is entered, depends on which 7 segment
      // it will be shown on the appropriate one
      showNumeric(key);
    }
          
  }
}

void showNumeric(char key_) {
  if (isLeft)
    number = 10 * (key_ - '0');
  else
    number += (key_ - '0');
  showOnSegment(key_, isLeft);
  isLeft = !isLeft;
}

void countDown(){
  isTimerOn = true;
  while (number != 0) {
    int yekan = number % 10;
    delay(500);
    if (!digitalRead(ldrPin))
      return;
    if (yekan != 0)
      showOnSegment((yekan - 1) + '0', false);
    else {
      showOnSegment('9', false);
      showOnSegment(((number / 10) - 1) + '0', true);  
    }
    Serial.println(number);
    number--;
  }
  isTimerOn = false;
}


void showOnSegment(byte num, bool left){
  // if sth has to be shown on the left 7-segment
  if (left){
    // set the first led(segment)'s status
    byte a = 50;
    if (num == '1' or num == '4')
      digitalWrite(a, LOW);
    else
      digitalWrite(a, HIGH);
      
    byte b = 49;  
    if (num == '6' or num == '5')
      digitalWrite(b, LOW);
    else
      digitalWrite(b, HIGH);

    byte c = 48;
    if (num == '2')
      digitalWrite(c, LOW);
    else
      digitalWrite(c, HIGH);
      
    byte d = 47;
    if (num == '1' or num == '4' or num == '7')
      digitalWrite(d, LOW);
    else
      digitalWrite(d, HIGH);

    byte e = 46;
    if (num == '0' or num == '2' or num == '6' or num == '8')
      digitalWrite(e, HIGH);
    else
      digitalWrite(e, LOW);

    byte f = 45;
    if (num == '1' or num == '2' or num == '3' or num == '7')
      digitalWrite(f, LOW);
    else
      digitalWrite(f, HIGH);

    byte g = 44;
    if (num == '1' or num == '0' or num == '7')
      digitalWrite(g, LOW);
    else
      digitalWrite(g, HIGH);           
      
  }
  // if the digit must be shown on the right 7-segment
  else {
      // set the first led(segment)'s status
    byte a1 = 20;
    if (num == '1' or num == '4')
      digitalWrite(a1, LOW);
    else
      digitalWrite(a1, HIGH);
      
    byte b1 = 19;  
    if (num == '6' or num == '5')
      digitalWrite(b1, LOW);
    else
      digitalWrite(b1, HIGH);

    byte c1 = 18;
    if (num == '2')
      digitalWrite(c1, LOW);
    else
      digitalWrite(c1, HIGH);
      
    byte d1 = 17;
    if (num == '1' or num == '4' or num == '7')
      digitalWrite(d1, LOW);
    else
      digitalWrite(d1, HIGH);

    byte e1 = 16;
    if (num == '0' or num == '2' or num == '6' or num == '8')
      digitalWrite(e1, HIGH);
    else
      digitalWrite(e1, LOW);

    byte f1 = 15;
    if (num == '1' or num == '2' or num == '3' or num == '7')
      digitalWrite(f1, LOW);
    else
      digitalWrite(f1, HIGH);

    byte g1 = 14;
    if (num == '1' or num == '0' or num == '7')
      digitalWrite(g1, LOW);
    else
      digitalWrite(g1, HIGH);    
  }
      
}