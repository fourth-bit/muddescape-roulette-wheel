#include <vector>

enum class ReedSwitchEdge {
  RISE,
  FALL,
  NO_CHANGE,
};

class ReedSwitchManagement {
public:
  ReedSwitchManagement() = default;
  explicit ReedSwitchManagement(std::vector<int> pins);

 
    std::vector<ReedSwitchEdge> UpdateSwitches(int debounce_micros);

private:
  int m_switch_count { 0 };
  std::vector<int> m_switches {};
  std::vector<int> m_last_switch_states {};
  std::vector<int> m_debounced_switch_states {};
  std::vector<int> m_last_switch_times {};
};
