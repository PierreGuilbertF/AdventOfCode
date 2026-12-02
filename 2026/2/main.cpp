#include <fstream>
#include <iostream>
#include <vector>

std::unordered_map<char, int> input_to_index = {{'r', 0}, {'o', 1}, {'y', 2},
                                                {'g', 3}, {'b', 4}, {'v', 5}};

std::vector<char> ParseInstructions(const std::string &input_filename) {
  std::ifstream input_file(input_filename);
  if (!input_file.is_open()) {
    std::cerr << "Could not parse: " << input_filename << std::endl;
    return std::vector<char>(0);
  }

  std::vector<char> instructions;
  std::string line;
  std::getline(input_file, line);
  for (const auto &input : line) {
    instructions.push_back(input);
  }
  return instructions;
}

int InputToOrder(char input) { return input_to_index.at(input); }

unsigned int ComputeTraveledDistance(const std::vector<char> &instructions) {
  unsigned int travel = 0;
  int current_position = InputToOrder('r');
  for (int k = 0; k < instructions.size(); ++k) {
    const char input = instructions[k];
    const int next_idx = InputToOrder(input);

    if (next_idx - current_position >= 1) { // We don't loop back
      travel += static_cast<unsigned int>(next_idx - current_position);
    } else if (next_idx - current_position == 0) { // Full loop
      travel += 6;
    } else {
      travel += 6 - current_position + next_idx;
    }
    current_position = next_idx;
  }
  return travel;
}

std::vector<char> ReaarangeInstructions(const std::vector<char> &instructions) {
  // The longest path for an input like 'r' is to have a following 'r'.
  // Thus, given an instruction, we want to have a pattern like 'rrrrrrrr' and
  // then 'ooooooo' etc.. The chain of repeted sequence will need to move in
  // reverse order to further maximize the path
  std::unordered_map<char, int> input_to_count;
  for (const auto &input : instructions) {
    if (input_to_count.count(input) == 0)
      input_to_count[input] = 0;
    auto &data = input_to_count.at(input);
    data += 1;
  }

  std::vector<char> rearranged_order;

  // Since we start from red, we will chain all reds.
  // then move to violet etc in reverse
  std::vector<char> reverse_order = {'r', 'v', 'b', 'g', 'y', 'o'};
  for (const auto &reverse_input : reverse_order) {
    if (input_to_count.count(reverse_input) != 0) {
      for (int k = 0; k < input_to_count.at(reverse_input); ++k) {
        rearranged_order.push_back(reverse_input);
      }
    }
  }
  return rearranged_order;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Provide input_puzzle.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string input_filename(argv[1]);
  std::vector<char> instructions = ParseInstructions(input_filename);
  if (instructions.size() == 0) {
    std::cerr << "Instructions are empty" << std::endl;
    return EXIT_FAILURE;
  }

  const unsigned int traveled_distance = ComputeTraveledDistance(instructions);
  std::cout << "Robot traveled: " << traveled_distance << std::endl;

  const std::vector<char> reaaranged_instructions =
      ReaarangeInstructions(instructions);
  const unsigned int rearranged_traveled_distance =
      ComputeTraveledDistance(reaaranged_instructions);
  std::cout << "Robot rearranged traveled: " << rearranged_traveled_distance
            << std::endl;

  return EXIT_SUCCESS;
}
