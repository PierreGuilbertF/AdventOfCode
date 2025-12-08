#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <sstream>
#include <vector>

void PrintManifold(const std::vector<std::string> &manifold_map) {
  std::stringstream ss;
  for (const auto &line : manifold_map) {
    ss << line << std::endl;
  }
  std::cout << "Manifold:" << std::endl << ss.str();
}

int ComputrBeamTrajectory(const std::vector<std::string> &manifold_map) {
  // Find the source
  std::map<std::pair<int, int>, int> current_beams;
  for (int j = 0; j < manifold_map[0].size(); ++j) {
    if (manifold_map[0][j] == 'S') {
      current_beams[std::make_pair(0, j)] = 1;
    }
  }

  int num_split = 0;
  int num_reality = 0;
  // Propagade the beams until all tachyon are gone
  while (current_beams.size() > 0) {
    std::map<std::pair<int, int>, int> next_beams;
    for (const auto &beam : current_beams) {
      std::pair<int, int> next_beam =
          std::make_pair(beam.first.first + 1, beam.first.second);
      // check if the tachyon is still in the manifold
      if (next_beam.first >= manifold_map.size()) {
        num_reality += beam.second;
        continue;
      }
      if (manifold_map[next_beam.first][next_beam.second] == '^') {
        // Take into account all the mani-world splits
        num_split += beam.second;
        const std::pair<int, int> left_beam =
            std::make_pair(next_beam.first, next_beam.second - 1);
        const std::pair<int, int> right_beam =
            std::make_pair(next_beam.first, next_beam.second + 1);
        // left part
        if (left_beam.second > 0) {
          if (next_beams.count(left_beam) != 0) {
            next_beams[left_beam] += beam.second;
          } else {
            next_beams[left_beam] = beam.second;
          }
        } else {
          num_reality += beam.second;
        }
        // right part
        if (right_beam.second < manifold_map[0].size()) {
          if (next_beams.count(right_beam) != 0) {
            next_beams[right_beam] += beam.second;
          } else {
            next_beams[right_beam] = beam.second;
          }
        } else {
          num_reality += beam.second;
        }
      } else {
        next_beams[next_beam] = beam.second;
      }
    }

    // Not optimal, copy
    current_beams = next_beams;
  }

  return num_reality;
}

int main(int argc, char **argv) {
  // Read the file
  std::ifstream input_file("7/input.txt");
  if (!input_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return EXIT_FAILURE;
  }

  // Load the instructions
  std::string line;
  std::vector<std::string> manifold_map;
  while (std::getline(input_file, line)) {
    manifold_map.push_back(line);
  }

  PrintManifold(manifold_map);

  // Compute beam trajectory
  const int num_split = ComputrBeamTrajectory(manifold_map);
  std::cout << "Beam was split: " << num_split << " times" << std::endl;

  return EXIT_SUCCESS;
}