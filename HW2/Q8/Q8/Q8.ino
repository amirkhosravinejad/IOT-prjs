/*************************************************************
  

  Rotate a servo using a slider!

  App dashboard setup:
    Slider widget (0...180) on V3
 *************************************************************/

/* Fill-in information from Blynk Device Info here */
#define BLYNK_TEMPLATE_ID           "TMPL56Y8y-4IF"
#define BLYNK_TEMPLATE_NAME         "Amirtemplate"
#define BLYNK_AUTH_TOKEN            "_aHHlDt-X0hkOuOtHWOyXkFc8ELLMheZ"

/* Comment this out to disable prints and save space */
#define BLYNK_PRINT Serial


#include <BlynkSimpleStream.h>
#include <Servo.h>

Servo servo;

BLYNK_WRITE(V3)
{
  int servo_value = param.asInt();
  Serial1.println(servo_value);
// servo.write();
}

void setup()
{
  // Debug console
  Serial.begin(115200);

  // Blynk will work through Serial1
  // Do not read or write this serial manually in your sketch
  Serial1.begin(9600);
  Blynk.begin(Serial1, BLYNK_AUTH_TOKEN);

  servo.attach(9);
}

void loop()
{
  Blynk.run();
}
