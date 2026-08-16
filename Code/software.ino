#include <Arduino.h>
#include <U8g2lib.h>
#include <SPI.h>
#include <Servo.h>

/*
Three servos:
Rotation
Elevation
Pinch

Display 1
CLK: 13
SDA/MOSI: 11
DC: 9
RST: 6 
CS: 5 

Dipslay 2
CLK: 13
SDA/MOSI: 11
DC: 9
RST: 7
CS: 6

*/

void clear(void);   // function prototypes
void send(void);    
void home(void);

// U8g2 stuff
#define dc_pin 9    // dc pin (common pin between two displays) 
// Dedicated pins for Display 1
#define cs_pin_1 5
#define rst_pin_1 8
// Dedicated pins for Display 2
#define cs_pin_2 6
#define rst_pin_2 7
// Declaring displays
// U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI
U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI display1(U8G2_R0, cs_pin_1, dc_pin, rst_pin_1);
U8G2_SSD1306_128X64_NONAME_F_4W_HW_SPI display2(U8G2_R0, cs_pin_2, dc_pin, rst_pin_2);


// servo stuff (pins)
#define servo_r x
#define servo_e x
#define servo_p x
// (homing positions)
#define servo_r_zero x
#define servo_e_zero x
#define servo_p_zero x


// ball position: L: Left , R: Right , M: Middle , U: Unknown
char ball = 'U';
// running state
bool first_run = true;
// buttons
#define ok_button 2
#define button_1 10
#define button_2 12

int side = 0; // which side is player 1.   0: undefined, 1: display 1 side, 2: display 2 side


void setup() {
  pinMode(ok_button, INPUT_PULLUP);
  pinMode(button_1, INPUT_PULLUP);
  pinMode(button_2, INPUT_PULLUP);

  // Initializing displays
  display1.begin();
  display2.begin();

  display1.setFont(u8g2_font_6x10_tr);
  display1.drawStr(7, 28, "Putting Motors Back");
  display1.drawStr(16, 40, "Back to place...");

  display2.setFont(u8g2_font_6x10_tr);
  display2.drawStr(7, 28, "Putting Motors Back");
  display2.drawStr(16, 40, "Back to place...");

  send();

  
  // servo initialization
  rotation.attach(servo_r); 
  elevation.attach(servo_e); 
  pinch.attach(servo_p); 
  // servo homing
  home();
  

  delay(1000);
  clear();

  // Ball placement confirmation
  while(ball != 'M') // while the ball is not in the middle
  {
    clear();

    display1.setFontMode(1);
    display1.setBitmapMode(1);
    display1.setFont(u8g2_font_6x10_tr);
    display1.drawStr(4, 10, "Please make sure the");
    display1.drawStr(22, 21, "ball is in the");
    display1.drawStr(10, 33, "center point, then");
    display1.drawStr(16, 44, "hold the button.");
    display1.drawRFrame(5, 49, 119, 13, 3);

    display2.setFontMode(1);
    display2.setBitmapMode(1);
    display2.setFont(u8g2_font_6x10_tr);
    display2.drawStr(4, 10, "Please make sure the");
    display2.drawStr(22, 21, "ball is in the");
    display2.drawStr(10, 33, "center point, then");
    display2.drawStr(16, 44, "hold the button.");
    display2.drawRFrame(5, 49, 119, 13, 3);

    send();

    for (int i = 8; (i < 119) && !digitalRead(ok_button); i++)
    {
        display1.drawRBox(5, 49, i, 13, 3);
        display2.drawRBox(5, 49, i, 13, 3);
        send();
        if (i == 118)
        {
            ball = 'M';
            delay(1);
        }
    }
  }
  clear();

  
  display1.setFont(u8g2_font_6x10_tr);
  display1.drawStr(16, 26, "Player 1, please");
  display1.drawStr(16, 36, "press the button");
  display1.drawStr(4, 46, "on your chosen side.");
  
  display2.setFont(u8g2_font_6x10_tr);
  display2.drawStr(16, 26, "Player 1, please");
  display2.drawStr(16, 36, "press the button");
  display2.drawStr(4, 46, "on your chosen side.");

  send();
  while(side == 0)
  {
    delay(30);

    if (!digitalRead(button_1))
    {
      delay(20);              // debounce
      if (!digitalRead(button_1)) 
      {
        side = 1; 
      }
    }
    else if (!digitalRead(button_2))
    {
      delay(20);
      if (!digitalRead(button_2))
      {
        side = 2;
      }
    }
  }

  clear();

}

void loop() {
  // game init
  int score_1 = 0;
  int score_2 = 0;

  clear();

  display1.setFont(u8g2_font_6x10_tr);
  display1.drawStr(7, 26, "Both players should");
  display1.drawStr(7, 36, "hold the buttons to");
  display1.drawStr(19, 46, "start the game.");

  display2.setFont(u8g2_font_6x10_tr);
  display2.drawStr(7, 26, "Both players should");
  display2.drawStr(7, 36, "hold the buttons to");
  display2.drawStr(19, 46, "start the game.");

  send();

while(true)
{
  if (!digitalRead(button_1) && !digitalRead(button_2))
  {
    break;
  }
}
for (int i = 0; i < 3; i++)
{
    clear():
    u8g2.setFont(u8g2_font_t0_17_tr);
    u8g2.drawStr(60, 36, "1");
    send();
    delay(1000);
}

clear();
uint32_t now = millis;
int time_left = 10;
while(millis() - now < 10000))
{

    clear();
    display1.setFont(u8g2_font_6x10_tr);
    display1.drawLine(63, 63, 63, -1);
    display1.drawLine(63, 32, 127, 32);
    display1.drawStr(2, 9, "Score:");
    display1.setCursor(17,36);
    display1.draw(score_1);
    display1.drawStr(67, 9, "Player 2:");
    display1.setCursor(85, 24);
    display1.draw(score_2);
    display1.drawStr(67, 43, "Time:");
    display1.setCursor(85, 58);
    display1.draw(time_left);

    display2.setFont(u8g2_font_6x10_tr);
    display2.drawLine(63, 63, 63, -1);
    display2.drawLine(63, 32, 127, 32);
    display2.drawStr(2, 9, "Score:");
    display2.setCursor(17,36);
    display2.draw(score_2);
    display2.drawStr(67, 9, "Player 1:");
    display2.setCursor(85, 24);
    display2.draw(score_1);
    display2.drawStr(67, 43, "Time:");
    display2.setCursor(85, 58);
    display2.draw(time_left);

    send();

    if (!digitalRead(button_1))
    {
        score_1++;
    }
    if (!digitalRead(button_2))
    {
        score_2++;
    }
}
  

if (score_1 > score_2)
{
    clear();
    display1.drawStr(16, 36, "Player one wins!");
    display2.drawStr(16, 36, "Player one wins!");
    send();
}
else if (score_1 < score_2)
{
    clear();
    display1.drawStr(16, 36, "Player two wins!");
    display2.drawStr(16, 36, "Player two wins!");
    send();
}
else if (score_1 == score_2)
{
    clear();
    display1.drawStr(16, 36, "Tie!");
    display2.drawStr(16, 36, "Tie!");
    send();
}

  delay(5000);
}


void clear(void)
{
  display1.clearBuffer();
  display2.clearBuffer();
  display1.sendBuffer();
  display2.sendBuffer();
}

void send(void)
{
  display1.sendBuffer();
  display2.sendBuffer();
}

void home(void)
{
  rotation.write(servo_r_zero);
  elevation.write(servo_e_zero);
  pinch.write(servo_p_zero);
}