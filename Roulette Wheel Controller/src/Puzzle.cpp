#include <Puzzle.h>

#include <algorithm>

Puzzle::Puzzle(std::vector<int> solution)
    : m_solution(std::move(solution))
{
    m_solution_buffer.reserve(m_solution.size());
    for (int i = 0; i < m_solution.size(); i++) {
        m_solution_buffer.push_back(-1);
    }
}

bool Puzzle::CheckSolution()
{
    return m_solution == m_solution_buffer;
}

bool Puzzle::UpdateSolution(int _switch)
{
    if (m_solution_buffer[m_solution_buffer.size() - 1] != _switch) {
        m_solution_buffer[0] = _switch;
        std::rotate(m_solution_buffer.begin(), m_solution_buffer.begin() + 1, m_solution_buffer.end());
    }
    return CheckSolution();
}