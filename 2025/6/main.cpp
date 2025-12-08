#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

enum Operation { addition = 1, multiplictation = 2 };

void LoadData(const std::string &line, std::vector<unsigned long long> &numbers,
              std::vector<Operation> &operations) {
  bool new_number = false;
  std::string s_number;
  for (const char val : line) {
    if (val == '+') {
      operations.push_back(Operation::addition);
      continue;
    }
    if (val == '*') {
      operations.push_back(Operation::multiplictation);
      continue;
    }

    if (val == ' ') {
      if (s_number.size() == 0)
        continue;
      numbers.push_back(std::stoull(s_number));
      s_number.clear();
      continue;
    }
    s_number.push_back(val);
  }
  if (s_number.size() != 0) {
    numbers.push_back(std::stoull(s_number));
  }
}

int main(int argc, char **argv) {
  // Read the file
  std::ifstream input_file("6/input.txt");
  if (!input_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return EXIT_FAILURE;
  }

  // Load the instructions
  std::vector<std::vector<unsigned long long>> numbers;
  std::vector<Operation> operations;
  std::string line;

  while (std::getline(input_file, line)) {
    std::vector<unsigned long long> numbers_for_this_line;
    LoadData(line, numbers_for_this_line, operations);
    std::cout << "Numbers loaded this line: " << std::endl;
    for (const auto &number : numbers_for_this_line)
      std::cout << number << "  ";
    std::cout << std::endl;
    if (numbers_for_this_line.size() != 0)
      numbers.push_back(numbers_for_this_line);
  }
  std::cout << "Operations: " << std::endl;
  for (const auto &operation : operations) {
    if (operation == Operation::addition)
      std::cout << "+ ";
    if (operation == Operation::multiplictation)
      std::cout << "* ";
  }
  std::cout << std::endl;

  int num_operations = operations.size();
  for (const auto &line_number : numbers) {
    if (line_number.size() != operations.size()) {
      std::cout << "WARNING: Expecting: " << operations.size()
                << " numbers and got: " << line_number.size() << std::endl;
    }
  }

  std::vector<unsigned long long> total(numbers[0].size());
  for (int k = 0; k < total.size(); ++k) {
    const Operation &operation = operations[k];
    if (operation == Operation::addition)
      total[k] = 0;
    if (operation == Operation::multiplictation)
      total[k] = 1;
  }
  for (int i = 0; i < numbers.size(); ++i) {
    for (int j = 0; j < numbers[i].size(); ++j) {
      const Operation &operation = operations[j];
      if (operation == Operation::addition) {
        total[j] += numbers[i][j];
      }
      if (operation == Operation::multiplictation) {
        total[j] *= numbers[i][j];
      }
    }
  }

  unsigned long long total_sum = 0;
  std::cout << "Line total: " << std::endl;
  for (int k = 0; k < total.size(); ++k) {
    std::cout << total[k] << " ";
    total_sum += total[k];
  }
  std::cout << std::endl;
  std::cout << "Final total is: " << total_sum << std::endl;

  return EXIT_SUCCESS;
}