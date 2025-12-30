#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define BUTTON_PIN 2
#define BUZZER_PIN 3

Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, -1);

bool buttonPressed = false;
bool finished = false;

void setup() 
{
  pinMode(BUTTON_PIN, INPUT_PULLUP);
  pinMode(BUZZER_PIN, OUTPUT);

  display.begin(SSD1306_SWITCHCAPVCC, 0x3C);
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
}

void loop() 
{
  if (digitalRead(BUTTON_PIN) == LOW && buttonPressed == false && finished == false) 
  {
    buttonPressed = true;

    for (int i = 10; i >= 0; i--) 
    {
      
      display.clearDisplay();
      display.setTextSize(5);
      display.setCursor(50, 16);
      display.print(i);
      display.setTextSize(1);
      display.setCursor(0, 0);
      display.print("Countdown to 2026");
      display.display();

      int beeps;
      if(i >= 6)
      {
        beeps = 1;
      } 
      else if(i >= 3) 
      {
        beeps = 3;
      }
      else
      {
        beeps = 5;
      }

      for(int b = 0 ; b < beeps ; b++)
      {
        tone(BUZZER_PIN,1200);
        delay(70);
        noTone(BUZZER_PIN);
        delay(90);
      }

      delay(1000 - beeps * 200);    
    }

   
    display.clearDisplay();
    display.setTextSize(3);
    display.setCursor(0, 20);
    display.println("BOOM!!!");
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.print("!*!*!*!*!*");
    display.display();

    
    tone(BUZZER_PIN, 1000);
    delay(2000);
    noTone(BUZZER_PIN);

    
    display.clearDisplay();
    display.setTextSize(2);
    display.setCursor(0, 0);
    display.println("Cheers to");
    display.setTextSize(3);
    display.setCursor(20, 25);
    display.println("*2026*");
    display.display();
    delay(6000);

    display.clearDisplay();
    display.display();

    finished = true;
  }

  if (digitalRead(BUTTON_PIN) == HIGH) 
  {
    buttonPressed = false;
    if(finished)
    {
      finished = false;
    }
  }
}