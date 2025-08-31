#include <Keypad.h>
#include <List.hpp>

unsigned char byteArray[4];
// int16_t bigNum = 800; // 16 bit integer to be sent
const uint8_t ROWS = 4;
const uint8_t COLS = 4;
// '#' is for entering a new poll, '=' for starting it 
// and '+' is for finishing the last poll
char keys[ROWS][COLS] = {
  { '7', '8', '9', '/' },
  { '4', '5', '6', '*' },
  { '1', '2', '3', '-' },
  { '#', '0', '=', '+' }
};
uint8_t colPins[ROWS] = { 9, 8, 7, 6 }; 
uint8_t rowPins[COLS] = { 13, 12, 11, 10 }; 
Keypad keypad = Keypad(makeKeymap(keys), rowPins, colPins, ROWS, COLS);

int choices = 0;

List<List<int>> polls = List<List<int>>();
void setup() {
  Serial.begin(9600); // Setting baud rate to 9600
  
}

void intToByteArray(int value, unsigned char *byteArray) {
    byteArray[0] = (value >> 24) & 0xFF;
    byteArray[1] = (value >> 16) & 0xFF;
    byteArray[2] = (value >> 8) & 0xFF;
    byteArray[3] = value & 0xFF;
}
List<int> new_poll = List<int>();
void loop(){ 

  char key = keypad.getKey();
  if (key) {
    bool entered_poll = false;
    Serial.println(key);
    // '#' is the key used for entering new poll
    if (key == '#'){
      // intToByteArray(choices, byteArray);
      // Serial.write(byteArray, 4);
      // delay(300);

      // new poll should be initialized
      new_poll = List<int>();
      choices = 0;

    }
    // if (entered_poll) {
      if (key <= '9' && key >= '0')
        choices = choices * 10 + (key - '0');
      if (key == '='){
        Serial.println(choices);
        for (int i = 0; i < choices; i++){
          new_poll.add(0);
          Serial.println(new_poll.get(i));
        }
      
        polls.add(new_poll);  
        for (int i = 0; i < polls.getSize(); i++){
        Serial.print("poll ");
        Serial.print(i + 1);
        Serial.print(":");
        List<int> poll_ = polls.get(i);
        for (int j = 0; j < poll_.getSize(); j++) {
          Serial.print(" ");
          Serial.print(poll_.get(j));
        }
        Serial.println();
        }
      }  
    // }
    
    // for finishing the poll
    if (key == '+') {
      entered_poll = false;
      // for (int i = 0; i < polls.size(); i++){
      //   Serial.print("poll ");
      //   Serial.print(i + 1);
      //   Serial.print(":");
      //   LinkedList<int> poll = polls.get(i);
      //   for (int j = 0; j < poll.size(); j++) {
      //     Serial.print(" ");
      //     Serial.print(poll.get(j));
      //   }
      //   Serial.println();
      // }
    }
  
  }
  
  // if (Serial.available() > 0) {
  //   char c = (char) (Serial.read());
  //   if (c == 'b'){
  //     delay(800);
  //   }
      
  // }
}
