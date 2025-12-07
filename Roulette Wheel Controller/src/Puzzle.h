#include <vector>

class Puzzle {
public:
  Puzzle() = default;

  explicit Puzzle(std::vector<int> solution);

  bool CheckSolution();

  bool UpdateSolution(int _switch);

private:
  std::vector<int> m_solution {};
  std::vector<int> m_solution_buffer {};
};
