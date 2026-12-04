#include <algorithm>
#include <cstdlib>
#include <fstream>
#include <functional>
#include <iostream>
#include <sstream>
#include <string>
#include <tuple>
#include <unordered_map>
#include <vector>

std::vector<std::vector<char>> ParseForest(const std::string &filename) {
  std::vector<std::vector<char>> forest;

  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open input file: " << filename << std::endl;
    return forest;
  }

  std::string line;
  while (std::getline(file, line)) {
    std::vector<char> forest_line;
    for (const auto &element : line)
      forest_line.push_back(element);
    forest.push_back(forest_line);
  }
  return forest;
}

void DisplayForest(const std::vector<std::vector<char>> &forest) {
  std::stringstream ss;
  for (const auto &line : forest) {
    for (const auto &element : line)
      ss << element;
    ss << std::endl;
  }
  std::cout << "Forest:" << std::endl << ss.str();
}

int BruteForceSquareNumbers(const std::vector<std::vector<char>> &forest) {
  int num_square = 0;
  for (int x = 0; x < forest.size(); ++x) {
    for (int y = 0; y < forest[x].size(); ++y) {
      int max_length = std::min(forest.size() - x, forest[x].size() - y);
      for (int length = 1; length < max_length; ++length) {
        if (forest[x][y] == '#' && forest[x + length][y] == '#' &&
            forest[x][y + length] == '#' &&
            forest[x + length][y + length] == '#') {
          num_square++;
        }
      }
    }
  }
  return num_square;
}

struct Location {
  int x = 0;
  int y = 0;

  bool operator==(const Location &other) const {
    return x == other.x && y == other.y;
  }
};

struct LocationHash {
  std::size_t operator()(const Location &loc) const {
    std::size_t seed = 0;
    seed ^= std::hash<int>{}(loc.x) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    seed ^= std::hash<int>{}(loc.y) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    return seed;
  }
};

using Int4 = std::tuple<int, int, int, int>;

struct Int4Hash {
  std::size_t operator()(const Int4 &t) const {
    std::size_t seed = 0;
    const auto hash_combine = [&seed](int v) {
      seed ^= std::hash<int>{}(v) + 0x9e3779b9 + (seed << 6) + (seed >> 2);
    };
    hash_combine(std::get<0>(t));
    hash_combine(std::get<1>(t));
    hash_combine(std::get<2>(t));
    hash_combine(std::get<3>(t));
    return seed;
  }
};

bool IsInside(const Location &location,
              const std::vector<std::vector<char>> &forest) {
  const int w = forest.size();
  const int h = forest[0].size();

  if (location.x >= 0 && location.x < w && location.y >= 0 && location.y < h)
    return true;
  return false;
}

Int4 GetKey(int i1, int i2, int i3, int i4) {
  std::vector<int> ints = {i1, i2, i3, i4};
  std::sort(ints.begin(), ints.end());
  Int4 result = {ints[0], ints[1], ints[2], ints[3]};
  return result;
}

int BruteForceRotatedSquareNumbers(
    const std::vector<std::vector<char>> &forest) {
  int num_square = 0;
  std::vector<Location> trees;
  std::unordered_map<Location, int, LocationHash> location_to_tree;
  for (int x = 0; x < forest.size(); ++x) {
    for (int y = 0; y < forest[x].size(); ++y) {
      if (forest[x][y] == '#') {
        Location location;
        location.x = x;
        location.y = y;
        location_to_tree[location] = trees.size();
        trees.push_back(location);
      }
    }
  }

  std::unordered_map<Int4, int, Int4Hash> map;
  for (int i1 = 0; i1 < trees.size(); ++i1) {
    const auto &t1 = trees[i1];
    for (int i2 = i1 + 1; i2 < trees.size(); ++i2) {
      const auto &t2 = trees[i2];
      Location direction;
      direction.x = t2.y - t1.y;
      direction.y = t1.x - t2.x;

      Location c1, c2;
      c1.x = t1.x + direction.x;
      c1.y = t1.y + direction.y;
      c2.x = t2.x + direction.x;
      c2.y = t2.y + direction.y;
      // We have a square
      if (location_to_tree.count(c1) && location_to_tree.count(c2)) {
        const int i3 = location_to_tree.at(c1);
        const int i4 = location_to_tree.at(c2);
        const Int4 square_key = GetKey(i1, i2, i3, i4);
        if (map.count(square_key) == 0) {
          num_square++;
          map[square_key] = 1;
        }
      }

      c1.x = t1.x - direction.x;
      c1.y = t1.y - direction.y;
      c2.x = t2.x - direction.x;
      c2.y = t2.y - direction.y;
      // We have a square
      if (location_to_tree.count(c1) && location_to_tree.count(c2)) {
        const int i3 = location_to_tree.at(c1);
        const int i4 = location_to_tree.at(c2);
        const Int4 square_key = GetKey(i1, i2, i3, i4);
        if (map.count(square_key) == 0) {
          num_square++;
          map[square_key] = 1;
        }
      }
    }
  }
  return num_square;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Program expect an input.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string filename(argv[1]);
  const std::vector<std::vector<char>> forest = ParseForest(filename);
  if (forest.size() == 0) {
    std::cerr << "Parsed an empty forest";
    return EXIT_FAILURE;
  }

  std::cout << "Number lines: " << forest.size() << std::endl;
  std::cout << "Detected: " << BruteForceSquareNumbers(forest) << " squares"
            << std::endl;
  std::cout << "Detected: " << BruteForceRotatedSquareNumbers(forest)
            << " rotated squares" << std::endl;

  return EXIT_SUCCESS;
}
