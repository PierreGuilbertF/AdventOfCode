#include <cstdlib>
#include <fstream>
#include <iostream>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

std::unordered_map<int, std::vector<int>>
ParseInput(const std::string &filename) {
  std::unordered_map<int, std::vector<int>> id_to_connected_list;
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open input: " << filename << std::endl;
    return id_to_connected_list;
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    const std::size_t dash = line.find('-');
    if (dash == std::string::npos) {
      std::cerr << "Invalid line: " << line << std::endl;
      continue;
    }

    const int id = std::stoi(line.substr(0, dash));
    std::stringstream ss(line.substr(dash + 1));
    std::string token;
    while (std::getline(ss, token, ',')) {
      const int connected_id = std::stoi(token);
      id_to_connected_list[id].push_back(connected_id);
    }
  }

  return id_to_connected_list;
}

void DisplayGrid(const std::vector<int> &grid, int n) {
  for (int i = 0; i < n; ++i) {
    for (int j = 0; j < n; ++j) {
      std::cout << grid[i * n + j];
      if (j + 1 < n) {
        std::cout << '\t';
      }
    }
    std::cout << std::endl;
  }
}

void SolvePuzzle(
    const std::unordered_map<int, std::vector<int>> &id_to_connected_list) {
  std::unordered_map<int, std::set<int>> id_to_full_list;
  for (const auto &[id, connected_list] : id_to_connected_list) {
    for (const int connected_id : connected_list) {
      id_to_full_list[id].insert(connected_id);
      // id is on the left, also appear on the right of connected_id
      id_to_full_list[connected_id].insert(id);
    }
  }

  int n = std::sqrt(static_cast<int>(id_to_full_list.size()));
  std::cout << "Processing a grid of size: " << n << std::endl;
  std::vector<bool> occupied(n * n, false);
  std::vector<int> grid(n * n, -1);
  std::unordered_map<int, std::pair<int, int>> id_to_location;
  std::unordered_map<int, bool> id_to_done;

  std::vector<int> queue;
  for (const auto &info : id_to_full_list) {
    if (info.second.size() == 2) {
      queue.push_back(info.first);
      id_to_location[info.first] = std::make_pair(0, 0);
      break;
    }
  }
  std::cout << "First id: " << queue[0] << std::endl;

  std::vector<std::pair<int, int>> directions = {
      std::make_pair(1, 0), std::make_pair(0, 1), std::make_pair(-1, 0),
      std::make_pair(0, -1)};
  int direction_idx = 0;
  while (queue.size() > 0) {
    // extract the id
    const int id = queue[queue.size() - 1];
    queue.pop_back();

    // already processed
    if (id_to_done.count(id))
      continue;

    // fill the grid
    const auto &location = id_to_location.at(id);
    grid[location.first + n * location.second] = id;
    occupied[location.first + n * location.second] = true;
    id_to_done[id] = true;

    std::cout << "Processing:" << id << std::endl;
    // remove current id from neighbor list
    for (const auto &neighbor_id : id_to_full_list.at(id)) {
      auto &list = id_to_full_list.at(neighbor_id);
      std::cout << neighbor_id << " Had " << list.size() << std::endl;
      if (list.count(id)) {
        list.erase(id);
      }
      std::cout << neighbor_id << " Has " << list.size() << std::endl;
    }

    // Add next value to process
    for (const auto &neighbor_id : id_to_full_list.at(id)) {
      const auto &list = id_to_full_list.at(neighbor_id);
      if (list.size() <= 2) {
        queue.push_back(neighbor_id);
        int next_x = location.first + directions[direction_idx].first;
        int next_y = location.second + directions[direction_idx].second;
        if (next_x < 0 && next_x >= n && next_y < 0 && next_y >= n) {
          direction_idx = (direction_idx + 1) % 4;
          int next_x = location.first + directions[direction_idx].first;
          int next_y = location.second + directions[direction_idx].second;
        }
        if (!occupied[next_x + n * next_y]) {
          id_to_location[neighbor_id] = std::make_pair(next_x, next_y);
          queue.push_back(neighbor_id);
        }
        break;
      }
    }
  }

  DisplayGrid(grid, n);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Provide input.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string filename(argv[1]);
  const std::unordered_map<int, std::vector<int>> id_to_connected_list =
      ParseInput(filename);
  if (id_to_connected_list.empty()) {
    std::cerr << "Puzzle is empty" << std::endl;
    return EXIT_FAILURE;
  }

  SolvePuzzle(id_to_connected_list);

  return EXIT_SUCCESS;
}
