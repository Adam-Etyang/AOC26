#include <algorithm>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

int solution(std::string fileName) {

  std::fstream input(fileName);
  if (!input.is_open()) {
    throw std::invalid_argument("File not found");
  }

  std::string line;
  std::vector<std::string> forest;
  while (std::getline(input, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    forest.push_back(line);
  }

  std::vector<std::pair<int, int>> grid_points;
  std::vector<std::vector<int>> cols(forest.size());
  for (int i = 0; i < forest.size(); i++) {
    for (int j = 0; j < forest[i].length(); j++) {
      if (forest[i][j] == '#') {
        grid_points.push_back({i, j});
        cols[i].push_back(j);
      }
    }
  }

  int squares = 0;

  for (int s = 0; s < grid_points.size(); s++) {
    for (int t = s + 1; t < grid_points.size(); t++) {

      int dr = grid_points[t].first - grid_points[s].first;
      int dc = grid_points[t].second - grid_points[s].second;

      std::pair<int, int> p3 = {grid_points[t].first - dc,
                                grid_points[t].second + dr};
      std::pair<int, int> p4 = {grid_points[s].first - dc,
                                grid_points[s].second + dr};

      if (grid_points[s] < grid_points[t] && grid_points[s] < p3 &&
          grid_points[s] < p4 &&
          (std::binary_search(grid_points.begin(), grid_points.end(), p3)) &&
          (std::binary_search(grid_points.begin(), grid_points.end(), p4))) {
        ++squares;
      }
    }
  }

  return squares;
}

int main() { std::cout << solution("input3.txt") << std::endl; }
