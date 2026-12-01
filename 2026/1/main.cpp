#include <fstream>
#include <iostream>

std::vector<unsigned int> ParseInput(const std::string &input_filename) {
  std::ifstream input(input_filename);
  if (!input.is_open()) {
    std::cerr << "Could not open file: " << input_filename << std::endl;
    return std::vector<unsigned int>(0);
  }

  std::vector<unsigned int> ids_list;
  std::string line;
  while (std::getline(input, line)) {
    ids_list.push_back(std::atoi(line.c_str()));
  }
  return ids_list;
}

std::pair<std::vector<unsigned int>, std::vector<unsigned int>>
GetKMostLeastRepresentedId(const std::vector<unsigned int> &ids_list,
                           int k = 3) {
  // Count ids
  std::unordered_map<unsigned int, unsigned int> id_to_count;
  for (const auto &id : ids_list) {
    if (id_to_count.count(id) == 0) {
      id_to_count[id] = 0;
    }
    auto &entry = id_to_count.at(id);
    entry += 1;
  }

  // Sort by count
  std::vector<std::pair<unsigned int, unsigned int>> count_id_pair;
  for (const auto &[id, count] : id_to_count) {
    count_id_pair.push_back(std::make_pair(count, id));
  }
  std::sort(count_id_pair.begin(), count_id_pair.end());

  for (const auto &pair : count_id_pair)
    std::cout << "Count: " << pair.first << std::endl;

  // Get highest K
  std::vector<unsigned int> most_represented;
  for (int i = count_id_pair.size() - 1; i > count_id_pair.size() - 1 - k;
       i--) {
    most_represented.push_back(count_id_pair[i].second);
  }

  // Get lowest K
  std::vector<unsigned int> least_represented;
  for (int i = 0; i < k; ++i) {
    least_represented.push_back(count_id_pair[i].second);
  }

  return std::make_pair(most_represented, least_represented);
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "CLI is expecting input.txt puzzle input" << std::endl;
    EXIT_FAILURE;
  }

  // Parse the input puzzle
  const std::string input_filename(argv[1]);
  std::vector<unsigned int> ids_list = ParseInput(input_filename);
  if (ids_list.size() == 0) {
    std::cerr << "Loaded an empty puzzle input" << std::endl;
    return EXIT_FAILURE;
  }

  std::cout << "Input puzzle has: " << ids_list.size() << " entries"
            << std::endl;

  const auto most_least_represented_ids =
      GetKMostLeastRepresentedId(ids_list, 3);
  unsigned int most_product = 1;
  for (int k = 0; k < 3; ++k) {
    most_product *= most_least_represented_ids.first[k];
  }
  std::cout << "Most represented product result: " << most_product << std::endl;
  unsigned int least_product = 1;
  for (int k = 0; k < 3; ++k) {
    least_product *= most_least_represented_ids.second[k];
  }
  std::cout << "Most represented product result: " << least_product
            << std::endl;

  return EXIT_SUCCESS;
}
