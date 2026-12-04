#include <algorithm>
#include <cstddef>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <vector>

int solution(std::string fileName) {
  std::ifstream input(fileName);
  if (!input.is_open()) {
    throw std::invalid_argument("No input file");
  }
  std::string line;
  std::unordered_map<int, int> map;
  while (std::getline(input, line)) {
    int id = std::stoi(line);
    ++map[id];
  }
  std::vector<std::pair<int, int>> ranks(map.begin(), map.end());

  std::sort(ranks.begin(), ranks.end(), [](const auto &a, const auto &b) {
    if (a.second != b.second)
      return a.second < b.second;
    return a.second > b.second;
  });

  const std::size_t limit = std::min<std::size_t>(3, ranks.size());
  int result = 1;
  for (size_t i = 0; i < limit; i++) {
    result *= ranks[i].first;
  }
  return result;
}

int main() { std::cout << solution("input.txt"); }
