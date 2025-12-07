#include "ReedSwitchManagement.h"

#include <Arduino.h>

ReedSwitchManagement::ReedSwitchManagement(std::vector<int> pins)
    : m_switches(std::move(pins))
{
    m_switch_count = m_switches.size();
    for (int i = 0; i < m_switch_count; i++) {
        pinMode(m_switches[i], INPUT);
        m_last_switch_states.push_back(digitalRead(m_switches[i]));
        m_debounced_switch_states.push_back(m_last_switch_states[i]);
        m_last_switch_times.push_back(micros());
    }
}
std::vector<ReedSwitchEdge> ReedSwitchManagement::UpdateSwitches(int debounce_micros)
{
    std::vector<ReedSwitchEdge> updates {};
    updates.reserve(m_switch_count);
    
    size_t cur_time = micros();
    
    // We must figure out which pins and what kind of change
    for (int i = 0; i < m_switch_count; i++) {
      /*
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
      } */
      int pin_state = digitalRead(m_switches[i]);
  
      if (pin_state != m_last_switch_states[i]) {
        // Reset the debounce timer
        m_last_switch_times[i] = cur_time;
      }
  
      if (cur_time - m_last_switch_times[i] > debounce_micros) {
        // Hopefully, this isn't still boucing (crossed fingers)
        
        if (m_debounced_switch_states[i] == pin_state) {
          updates.push_back(ReedSwitchEdge::NO_CHANGE);
        } else if (pin_state == HIGH) {
          updates.push_back(ReedSwitchEdge::RISE);
        } else {
          updates.push_back(ReedSwitchEdge::FALL);
        }
        
        m_debounced_switch_states[i] = pin_state;
      } else {
        updates.push_back(ReedSwitchEdge::NO_CHANGE);
      }
  
      m_last_switch_states[i] = pin_state;
    }
    
    
    return updates;
  }