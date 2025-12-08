#include <array>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <unordered_set>
#include <vector>

struct PairDistance {
  int idx1;
  int idx2;
  double distance;
};

int GetCircuitsIdx(const std::vector<std::unordered_set<int>> &circuits,
                   int idx) {
  int circuit_idx = -1;
  for (int k = 0; k < circuits.size(); ++k) {
    if (circuits[k].count(idx) != 0)
      return k;
  }
  return circuit_idx;
}

int main(int argc, char **argv) {
  // Read the file
  std::ifstream input_file("8/input.txt");
  if (!input_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return EXIT_FAILURE;
  }

  // Load the instructions
  std::vector<std::array<double, 3>> points;
  std::string line;
  while (std::getline(input_file, line)) {
    std::stringstream ls(line);
    std::string value;
    std::array<double, 3> p;

    for (int i = 0; i < 3; i++) {
      if (!std::getline(ls, value, ',')) {
        std::cerr << "Format error on line: " << line << std::endl;
        return 1;
      }
      p[i] = std::stod(value);
    }
    points.push_back(p);
  }

  // Display points
  for (const auto &p : points) {
    std::cout << p[0] << " " << p[1] << " " << p[2] << "\n";
  }

  // Create all the pairs distances
  std::vector<PairDistance> distances;
  for (int i = 0; i < points.size(); ++i) {
    for (int j = i + 1; j < points.size(); ++j) {
      const double distance =
          (points[i][0] - points[j][0]) * (points[i][0] - points[j][0]) +
          (points[i][1] - points[j][1]) * (points[i][1] - points[j][1]) +
          (points[i][2] - points[j][2]) * (points[i][2] - points[j][2]);
      PairDistance p = {i, j, distance};
      distances.push_back(p);
    }
  }

  // Sort the pair distances
  std::sort(distances.begin(), distances.end(),
            [](const PairDistance &a, const PairDistance &b) {
              return a.distance < b.distance;
            });

  std::vector<std::unordered_set<int>> circuits;
  for (int k = 0; k < distances.size(); ++k) {
    const auto &p = distances[k];
    int circuit_idx1 = GetCircuitsIdx(circuits, p.idx1);
    int circuit_idx2 = GetCircuitsIdx(circuits, p.idx2);

    int total_joke = 0;
    for (const auto &c : circuits)
      total_joke += c.size();

    // None of them are part of a circuit, create a new one
    if (circuit_idx1 == -1 && circuit_idx2 == -1) {
      std::unordered_set<int> new_circuit;
      new_circuit.insert(p.idx1);
      new_circuit.insert(p.idx2);
      circuits.push_back(new_circuit);
    } else if (circuit_idx1 == circuit_idx2) {
      // Part of the same circuit already, nothing to do
      continue;
    } else if (circuit_idx1 == -1) {
      // We add idx 1 to the circuit of idx 2
      circuits[circuit_idx2].insert(p.idx1);
    } else if (circuit_idx2 == -1) {
      // We add idx 2 to the circuit of idx 1
      circuits[circuit_idx1].insert(p.idx2);
    } else {
      // Most complicated case, they are already belonging to
      // different circuits, we need to merge the wo.
      std::unordered_set<int> merged_circuit;
      merged_circuit.insert(circuits[circuit_idx1].begin(),
                            circuits[circuit_idx1].end());
      merged_circuit.insert(circuits[circuit_idx2].begin(),
                            circuits[circuit_idx2].end());

      // Now, remove the old circuits and add the new one
      std::vector<std::unordered_set<int>> new_circuits;
      for (int k = 0; k < circuits.size(); ++k) {
        if (k == circuit_idx1 || k == circuit_idx2)
          continue;
        new_circuits.push_back(circuits[k]);
      }
      new_circuits.push_back(merged_circuit);
      circuits.clear();
      circuits = new_circuits;
    }

    if (circuits.size() == 1 && circuits[0].size() == points.size()) {
      std::cout << "Everything has been connected" << std::endl;
      std::cout << "Merging: " << points[p.idx1][0] << ", " << points[p.idx1][1]
                << ", " << points[p.idx1][2] << std::endl;
      std::cout << "Merging: " << points[p.idx2][0] << ", " << points[p.idx2][1]
                << ", " << points[p.idx2][2] << std::endl;
      std::cout << "Product of X: " << points[p.idx1][0] * points[p.idx2][0]
                << std::endl;
      break;
    }
  }

  // Now, sort the circuits based on their length
  std::sort(
      circuits.begin(), circuits.end(),
      [](const std::unordered_set<int> &a, const std::unordered_set<int> &b) {
        return a.size() < b.size();
      });

  // Get the 3 biggest circuits
  const int biggest = circuits[circuits.size() - 1].size();
  const int second = circuits[circuits.size() - 2].size();
  const int third = circuits[circuits.size() - 3].size();

  std::cout << "Biggest: " << biggest << ", " << second << ", " << third
            << std::endl;
  const unsigned long long product = static_cast<unsigned long long>(biggest) *
                                     static_cast<unsigned long long>(second) *
                                     static_cast<unsigned long long>(third);
  std::cout << "Answer: " << product << std::endl;

  return EXIT_SUCCESS;
}