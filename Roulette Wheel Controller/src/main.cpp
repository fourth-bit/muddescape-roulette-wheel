#include <vector>
#include <memory>
#include <algorithm>

#include <Arduino.h>
#include <muddescapes.h>

#include "ReedSwitchManagement.h"
#include "Puzzle.h"

ReedSwitchManagement g_switches;
Puzzle g_puzzle;

bool g_activate { false };
bool switches[4];

void solve_puzzle();
void reset_puzzle();

MuddEscapes& puzzle = MuddEscapes::getInstance();
muddescapes_callback callbacks[]{ {"Open Roulette Door", solve_puzzle}, {"Reset Roulette Door", reset_puzzle}, {nullptr, nullptr} };
muddescapes_variable inspectable_variabes[] { { "Roulette Door Open?", &g_activate }, 
                                              { "Reed Switch 0", &switches[0] }, 
                                              { "Reed Switch 1", &switches[1]}, 
                                              { "Reed Switch 2", &switches[2]}, 
                                              { "Reed Switch 3", &switches[3]}, 
                                              { nullptr, nullptr, 0 } };

void setup() {
  Serial.begin(115200);

  puzzle.init("Claremont-ETC", "Cl@remontI0T", "mqtt://broker.hivemq.com", "Roulette Wheel Door", callbacks, inspectable_variabes);
  reset_puzzle();
}

void loop() {
  auto updates = g_switches.UpdateSwitches(0);
  
  for (int i = 0; i < updates.size(); i++) {
    if (updates[i] == ReedSwitchEdge::RISE) {
      g_puzzle.UpdateSolution(i);
      Serial.print("Switch ");
      Serial.print(i);
      Serial.println(" Activated");
    

      for (int i = 0; i < 4; i++) {
        switches[i] = false;
      }
  

      switches[i] = true;
    } else if (updates[i] == ReedSwitchEdge::FALL) {
      Serial.print("Switch ");
      Serial.print(i);
      Serial.println(" Deactivated");
      switches[i] = false;
    }
  }

  if (g_puzzle.CheckSolution() && !g_activate) {
    solve_puzzle();
  }

  puzzle.update();
}


void solve_puzzle() {
  Serial.println("Solved");
  puzzle.call_remote_fn("Roulette Wheel Door Opener", "Unlock Door");
  g_activate = true;
}

void reset_puzzle() {
  // For whatever reason, 13 and 15 don't need pulldown resistors, but
  // the rest only worked with 12kOhm resistors 
  // We had 32 working before, but 27 and 14 should work with a pulldown resistor
  g_switches = ReedSwitchManagement({ 13, 15, 21, 34 });
  g_puzzle = Puzzle({ 3, 0, 1, 2, 1, 2, 3, 0 });
  puzzle.call_remote_fn("Roulette Wheel Door Opener", "Lock Door");
  g_activate = false;
}

/*
const int SWITCH_COUNT = 4;

// For whatever reason, 13 and 15 don't need pulldown resistors, but
// the rest only worked with 12kOhm resistors
// We had 32 working before, but 27 and 14 should work with a pulldown resistor

// These are the pins that we tie each reed switch to
int REED_SWITCH_PINS[] { 13, 15, 21, 34 };

// We desparately need to debounce our switches, so this is the last read state of a
// switch, NOT our current idea of what it reads
int LAST_SWITCH_STATES[SWITCH_COUNT];

// These are our current (if 50ms out of date) idea of what the switches read
int SWITCH_STATES[SWITCH_COUNT];

// We must track the last time the switch switched for debounce reasons
size_t SWITCH_LAST_CHANGE_TIME[SWITCH_COUNT];

// Legacy way to track which switches changed
bool SWITCH_CHANGE_FLAGS[SWITCH_COUNT];

void setup() {
  Serial.begin(230400);

  // All this data is easier to manage in arrays
  for (int i = 0; i < SWITCH_COUNT; i++) {
    pinMode(REED_SWITCH_PINS[i], INPUT);
    SWITCH_STATES[i] = digitalRead(REED_SWITCH_PINS[i]);
    LAST_SWITCH_STATES[i] = SWITCH_STATES[i];
    SWITCH_LAST_CHANGE_TIME[i] = micros(); // The value in here actually doesn't matter at the moment
    SWITCH_CHANGE_FLAGS[i] = false;
  }

  Serial.println("All Enabled");
}


void loop() {
  // We must figure out which pin and what kind of change
  for (int i = 0; i < SWITCH_COUNT; i++) {
    int pin_state = digitalRead(REED_SWITCH_PINS[i]);
    // int pin_state = digitalRead(i);

    size_t cur_time = micros();
    if (pin_state != LAST_SWITCH_STATES[i]) {
      // Reset the debounce timer
      SWITCH_LAST_CHANGE_TIME[i] = cur_time;
    }

    if (cur_time - SWITCH_LAST_CHANGE_TIME[i] >= 0) { // 50 ms
      // Then we've id'd a real change
      SWITCH_CHANGE_FLAGS[i] = SWITCH_STATES[i] != pin_state;
      SWITCH_STATES[i] = pin_state;
    }

    LAST_SWITCH_STATES[i] = pin_state;
  }
  
  for (int i = 0; i < SWITCH_COUNT; i++) {
    if (SWITCH_CHANGE_FLAGS[i] == true) {
      SWITCH_CHANGE_FLAGS[i] = false;

      Serial.print("Reed Switch ");
      Serial.print(i);
      if (SWITCH_STATES[i] == HIGH) {
        Serial.println(" Activated");
      } else {
        Serial.println(" Deactivated");
      }
    }
  }
}
*/
