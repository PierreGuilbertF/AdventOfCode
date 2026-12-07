#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

enum OperationType {
  append = 0,
  multiply = 1,
  divide = 2,
  replace = 3,
  oct = 4,
  backspace = 5
};

struct Operations {
  OperationType type = append;
  int value = 0; // append / multiply / divide
  int from = 0;  // replace
  int to = 0;    // replace
};

std::vector<Operations> ParseInput(const std::string &filename) {
  std::vector<Operations> operations;
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open input: " << filename << std::endl;
    return operations;
  }

  std::string line;
  if (!std::getline(file, line)) {
    return operations;
  }

  std::stringstream ss(line);
  std::string token;
  while (ss >> token) {
    if (token.size() < 2 || token.front() != '[' || token.back() != ']') {
      std::cerr << "Invalid token: " << token << std::endl;
      continue;
    }
    const std::string content = token.substr(1, token.size() - 2);

    Operations op;
    if (content == "oct") {
      op.type = oct;
    } else if (content == "bksp") {
      op.type = backspace;
    } else if (!content.empty() && content[0] == '*') {
      op.type = multiply;
      op.value = std::stoi(content.substr(1));
    } else if (!content.empty() && content[0] == '/') {
      op.type = divide;
      op.value = std::stoi(content.substr(1));
    } else {
      const std::size_t arrow = content.find("->");
      if (arrow != std::string::npos) {
        op.type = replace;
        op.from = std::stoi(content.substr(0, arrow));
        op.to = std::stoi(content.substr(arrow + 2));
      } else {
        op.type = append;
        op.value = std::stoi(content);
      }
    }
    operations.push_back(op);
  }

  return operations;
}

std::string PrintCombination(const std::vector<int> &combination,
                             int num_operations) {
  std::stringstream ss;
  for (int k = 0; k < num_operations; ++k) {
    int value = 0;
    for (int i = 0; i < combination.size(); ++i) {
      if (k == combination[i])
        value = 1;
    }
    ss << value;
  }
  return ss.str();
}

bool NextCombinationExclusive(std::vector<int> &combination,
                              int num_operations) {
  // Start from last index and try to increment it
  for (int k = combination.size() - 1; k >= 0; k--) {
    // Try to increment this index:
    combination[k] += 1;
    int offset = combination.size() - 1 - k;

    // Valid, set all next point to following
    if (combination[k] < num_operations - offset) {
      for (int i = combination.size() - 1; i > k; i--) {
        combination[i] = combination[k] + i - k;
      }
      return true;
    }
  }
  return false;
}

bool NextCombination(std::vector<int> &combination, int num_operations) {
  // Start from last index and try to increment it
  for (int k = combination.size() - 1; k >= 0; k--) {
    combination[k]++;
    if (combination[k] == num_operations) {
      if (k == 0)
        return false;
      combination[k] = 0;
    } else {
      return true;
    }
  }
  return false;
}

void ApplyOperation(const Operations &operation, std::string &value,
                    bool max_digit = false) {
  std::string old_value = value;
  if (operation.type == OperationType::append) {
    if (value == "0") {
      value = std::to_string(operation.value);
    } else {
      value += std::to_string(operation.value);
    }
  } else if (operation.type == OperationType::multiply) {
    value = std::to_string(std::stoi(value) * operation.value);
  } else if (operation.type == OperationType::divide) {
    value = std::to_string(std::stoi(value) / operation.value);
  } else if (operation.type == OperationType::replace) {
    const std::string from = std::to_string(operation.from);
    const std::string to = std::to_string(operation.to);
    std::string result;
    for (std::size_t i = 0; i < value.size();) {
      if (value.compare(i, from.size(), from) == 0) {
        result += to;
        i += from.size();
      } else {
        result.push_back(value[i]);
        ++i;
      }
    }
    value = result;
  } else if (operation.type == OperationType::oct) {
    // Replace value with its octal digits, read as decimal (123 -> 173 -> 255)
    int n = std::stoi(value);
    if (n == 0) {
      value = "0";
    } else {
      std::string octal;
      while (n > 0) {
        octal.insert(octal.begin(), static_cast<char>('0' + (n % 8)));
        n /= 8;
      }
      value = octal;
    }
  } else if (operation.type == OperationType::backspace) {
    if (value.size() <= 1) {
      value = "0";
    } else {
      value.pop_back();
    }
  }
  if (max_digit && value.size() > 4) {
    value = old_value;
  }
}

int GetCombinationValue(const std::vector<Operations> &operations,
                        const std::vector<int> &combination,
                        bool max_digit = false) {
  std::string value("0");
  for (int k = 0; k < combination.size(); ++k) {
    const auto &operation = operations[combination[k]];
    ApplyOperation(operation, value, max_digit);
  }
  return std::atoi(value.c_str());
}

std::string GetCombinationValue2(const std::vector<Operations> &operations,
                                 const std::vector<int> &combination,
                                 const std::string &initial_value) {
  std::string value = initial_value;
  for (int k = 0; k < combination.size(); ++k) {
    const auto &operation = operations[combination[k]];
    ApplyOperation(operation, value, true);
  }
  return value;
}

void SumAllNumberReached(const std::vector<Operations> &operations,
                         int max_press, bool max_digit = false) {
  int sum = 0;
  std::unordered_map<int, int> unique_values;
  for (int num_press = 0; num_press <= max_press; ++num_press) {
    std::vector<int> combination(num_press, 0);
    do {
      const int value = GetCombinationValue(operations, combination, max_digit);
      unique_values[value] = value;
    } while (NextCombination(combination, operations.size()));
  }

  for (const auto &value : unique_values)
    sum += value.second;
  std::cout << "Sum is: " << sum << std::endl;
}

void TreeSearchCombination(const std::vector<Operations> &operations) {
  int sum = 0;

  std::unordered_map<int, int> unique_value;
  std::vector<std::string> queue;
  queue.push_back("0");
  while (queue.size() > 0) {
    const std::string value = queue[queue.size() - 1];
    queue.pop_back();
    const int value_int = std::atoi(value.c_str());

    // We already have this value
    if (unique_value.count(value_int))
      continue;

    // Add the value
    unique_value[value_int] = value_int;
    // Exploren the other ones
    for (int k = 0; k < operations.size(); ++k) {
      std::vector<int> combination = {k};
      const std::string next_value =
          GetCombinationValue2(operations, combination, value);
      queue.push_back(next_value);
    }
  }

  for (const auto &value : unique_value)
    sum += value.second;

  std::cout << "Sum is: " << sum << std::endl;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Provide input.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string filename(argv[1]);
  const std::vector<Operations> operations = ParseInput(filename);
  if (operations.empty()) {
    std::cerr << "Puzzle is empty" << std::endl;
    return EXIT_FAILURE;
  }

  std::cout << "Part 1: " << std::endl;
  SumAllNumberReached(operations, 3);

  std::cout << "Part 2: " << std::endl;
  TreeSearchCombination(operations);

  return EXIT_SUCCESS;
}
