#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int solution(std::string fileName) {
  std::ifstream input(fileName);
  if (!input.is_open()) {
    throw std::invalid_argument("No input file");
  }
  int distance = 0;
  int r = 0;
  int o = 1;
  int y = 2;
  int g = 3;
  int b = 4;
  int v = 5;
  std::vector<char> colors;
  char ch;
  while (input.get(ch)) {
    if (ch == '\n' || ch == '\r') {
      continue;
    }
    colors.push_back(ch);
  }

  int curr = 0;
  const std::string cycle = "roygbv";
  for (std::size_t i = 0; i < colors.size(); i++) {
    ch = colors[i];
    std::size_t pos = cycle.find(ch);
    if (pos == std::string::npos)
      continue;
    int next = static_cast<int>(pos);
    int step = ((next - curr - 1 + 6) % 6) + 1;
    distance += step;
    curr = next;
  }

  return distance;
}

int main() { std::cout << solution("input2.txt") << std::endl; }
