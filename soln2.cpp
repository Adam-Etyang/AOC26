#include <fstream>
#include <iostream>
#include <numeric>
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
  int counts[6] = {0};
  for (std::size_t i = 0; i < colors.size(); i++) {
    ch = colors[i];
    std::size_t pos = cycle.find(ch);
    if (pos == std::string::npos)
      continue;
    counts[static_cast<int>(pos)]++;
  }

  std::size_t rem =
      std::accumulate(counts, counts + (sizeof(counts) / sizeof(counts[0])), 0);
  while (rem > 0) {
    int next_best = -1;
    int best_cost = -1;
    for (std::size_t c = 0; c < 6; c++) {
      int cost = ((static_cast<int>(c) - curr - 1 + 6) % 6) + 1;
      if (counts[c] > 0 && cost > best_cost) {
        best_cost = cost;
        next_best = static_cast<int>(c);
      }
    }

    int step = ((next_best - curr - 1 + 6) % 6) + 1;

    distance += step;
    counts[next_best]--;
    rem--;
    curr = next_best;
  }
  return distance;
}

int main() { std::cout << solution("input2.txt") << std::endl; }
