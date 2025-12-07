// 120 OHM RESISTORS RYAN, REMEMBER THIS!!!!

#include <Arduino.h>
#include <muddescapes.h>

bool g_input1 { false };
bool g_input2 { false };
bool g_input3 { false };

void resetPuzzle();
void inputCallback1();
void inputCallback2();
void inputCallback3();

MuddEscapes& puzzle = MuddEscapes::getInstance();
muddescapes_callback callbacks[] { 
  { "Reset Roulette Wheel Display", resetPuzzle },
  { "Activate Input 1", inputCallback1 }, 
  { "Activate Input 2", inputCallback2 },
  { "Activate Input 3", inputCallback3 },
  { nullptr, nullptr }
};

muddescapes_variable variables[] { 
  { "Input 1 Active", &g_input1 },
  { "Input 2 Active", &g_input2 },
  { "Input 3 Active", &g_input3 },
  { nullptr, nullptr, false }
};

int g_display_pin_1 = 14;
int g_display_pin_2 = 32;
int g_display_pin_3 = 17;
int g_display_pin_4 = 21;

void setup() {
  Serial.begin(230400);
  pinMode(g_display_pin_1, OUTPUT);
  pinMode(g_display_pin_2, OUTPUT);
  pinMode(g_display_pin_3, OUTPUT);
  pinMode(g_display_pin_4, OUTPUT);
  
  resetPuzzle();
  puzzle.init("Claremont-ETC", "Cl@remontI0T", "mqtt://broker.hivemq.com", "Roulette Wheel Door Display", callbacks, variables);
}

void loop() {
  delay(100);
  puzzle.update();
}

void resetPuzzle()
{
  g_input1 = false;
  g_input2 = false;
  g_input3 = false;
  digitalWrite(g_display_pin_1, LOW);
  digitalWrite(g_display_pin_2, LOW);
  digitalWrite(g_display_pin_3, LOW);
  digitalWrite(g_display_pin_4, LOW);
}

void inputCallback1()
{
  g_input1 = true;
  digitalWrite(g_display_pin_2, HIGH);
}

void inputCallback2()
{
  g_input2 = true;
  digitalWrite(g_display_pin_1, HIGH);
  digitalWrite(g_display_pin_3, HIGH);
}

void inputCallback3()
{
  g_input3 = true;
  digitalWrite(g_display_pin_4, HIGH);
}