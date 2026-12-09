#include <algorithm>
#include <fstream>
#include <iostream>
#include <set>
#include <stdexcept>
#include <string>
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

  std::set<std::pair<int, int>> grid_points;
  std::vector<std::vector<int>> cols(forest.size());
  for (int i = 0; i < forest.size(); i++) {
    for (int j = 0; j < forest[i].length(); j++) {
      if (forest[i][j] == '#') {
        grid_points.insert({i, j});
        cols[i].push_back(j);
      }
    }
  }

  int squares = 0;
  for (int r = 0; r < cols.size(); r++) {
    const auto &row_cols = cols[r];
    for (int s = 0; s < row_cols.size(); s++) {
      for (int t = s + 1; t < row_cols.size(); t++) {
        int cols_left = row_cols[s];
        int cols_right = row_cols[t];
        int span = cols_left - cols_right;

        int target_row = r + span;
        if (grid_points.count({target_row, cols_left}) &&
            grid_points.count({target_row, cols_right})) {
          ++squares;
        }
      }
    }
  }

  return squares;
}

int main() { std::cout << solution("input3.txt") << std::endl; }
