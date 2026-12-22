#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

#include <Eigen/Sparse>

enum Type {
  at = 0,
  from = 1,
  between = 2,
  reverse_from = 3,
  reverse_between = 4,
};

struct Instruction {
public:
  // Type of the instruction
  Type type;
  // Key for which the instruction is for
  std::string key;
  // Keys mentionned in the instruction
  std::string key1;
  std::string key2;
  // Location indication
  int x, y;
  // instruction id
  int id;
};

const std::string shovel_key = "SHOVEL";

std::unordered_map<std::string, std::vector<Instruction>>
ParseInput(const std::string &filename) {
  std::unordered_map<std::string, std::vector<Instruction>> instructions;
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cerr << "Could not open input: " << filename << std::endl;
    return instructions;
  }

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty()) {
      continue;
    }

    std::stringstream ss(line);
    std::string name, is, word;
    ss >> name >> is >> word;

    Instruction instruction{};
    instruction.key = name;

    if (word == "at") { // "A is at 10606,13707"
      instruction.type = Type::at;
      char comma;
      ss >> instruction.x >> comma >> instruction.y;
    } else if (word == "between") { // "D is between E and B"
      instruction.type = Type::between;
      std::string and_word;
      ss >> instruction.key1 >> and_word >> instruction.key2;
    } else { // "B is +17,-161 from A"
      instruction.type = Type::from;
      const std::size_t comma = word.find(',');
      if (comma == std::string::npos) {
        std::cerr << "Invalid line: " << line << std::endl;
        continue;
      }
      instruction.x = std::stoi(word.substr(0, comma));
      instruction.y = std::stoi(word.substr(comma + 1));
      std::string from_word;
      ss >> from_word >> instruction.key1;
    }

    if (ss.fail()) {
      std::cerr << "Invalid line: " << line << std::endl;
      continue;
    }
    instructions[instruction.key].push_back(instruction);
  }
  return instructions;
}

const std::pair<int, int> invalid_location(-123456, -123456);
bool IsLocationValid(const std::pair<int, int> &location) {
  if (location.first == invalid_location.first &&
      location.second == invalid_location.second)
    return false;
  return true;
}

std::pair<int, int> FindLocationForKey(
    const std::string &key,
    const std::unordered_map<std::string, std::vector<Instruction>>
        &instructions) {
  if (instructions.count(key) == 0) {
    return invalid_location;
  }

  // Use instruction until one of them allow to recover the location
  const auto &key_instructions = instructions.at(key);
  for (const auto &instruction : key_instructions) {
    if (instruction.type == Type::at) {
      return std::make_pair(instruction.x, instruction.y);
    } else if (instruction.type == Type::from) {
      const auto from_location =
          FindLocationForKey(instruction.key1, instructions);
      if (!IsLocationValid(from_location))
        continue;
      const int x = instruction.x + from_location.first;
      const int y = instruction.y + from_location.second;

      return std::make_pair(x, y);
    } else {
      const auto location_1 =
          FindLocationForKey(instruction.key1, instructions);
      const auto location_2 =
          FindLocationForKey(instruction.key2, instructions);
      if (!IsLocationValid(location_1) || !IsLocationValid(location_2))
        continue;

      return std::make_pair((location_1.first + location_2.first) / 2,
                            (location_1.second + location_2.second) / 2);
    }
  }

  return invalid_location;
}

void FindShovelLocation(
    const std::unordered_map<std::string, std::vector<Instruction>>
        &instructions) {
  // We will proceed backward, starting from the shovel and retrieving necessary
  // thing
  if (instructions.count(shovel_key) == 0) {
    std::cerr << "No Shovel key found in instructions" << std::endl;
    return;
  }

  const auto shovel_location = FindLocationForKey(shovel_key, instructions);
  std::cout << "Shovel location is: " << shovel_location.first << ", "
            << shovel_location.second << std::endl;
  return;
}

int RemoveResolvedInstructions(
    std::vector<Instruction> &instructions,
    const std::unordered_map<std::string, std::pair<int, int>> &locations) {
  std::unordered_map<int, int> id_to_remove;
  for (const auto &instruction : instructions) {
    if (instruction.type == Type::at && locations.count(instruction.key) > 0) {
      id_to_remove[instruction.id] = instruction.id;
    } else if (instruction.type == Type::from &&
               locations.count(instruction.key) > 0 &&
               locations.count(instruction.key1) > 0) {
      id_to_remove[instruction.id] = instruction.id;
    } else if (instruction.type == Type::between &&
               locations.count(instruction.key) > 0 &&
               locations.count(instruction.key1) > 0 &&
               locations.count(instruction.key2) > 0) {
      id_to_remove[instruction.id] = instruction.id;
    }
  }
  std::cout << "Removing: " << id_to_remove.size() << " instructions"
            << std::endl;

  std::vector<Instruction> temp;
  for (const auto &instruction : instructions) {
    if (id_to_remove.count(instruction.id) > 0)
      continue;
    temp.push_back(instruction);
  }
  instructions = temp;
  return id_to_remove.size();
}

std::unordered_map<std::string, std::vector<Instruction>>
BuildFullInstructions(const std::vector<Instruction> &instructions) {
  std::unordered_map<std::string, std::vector<Instruction>> full_problem;
  for (const auto &instruction : instructions) {
    full_problem[instruction.key].push_back(instruction);
    if (instruction.type == Type::from) {
      auto temp_instruction = instruction;
      temp_instruction.type = Type::reverse_from;
      temp_instruction.key = instruction.key1;
      temp_instruction.key1 = instruction.key;
      full_problem[instruction.key1].push_back(temp_instruction);
    } else if (instruction.type == Type::between) {
      auto temp_instruction_1 = instruction;
      temp_instruction_1.type = Type::reverse_between;
      temp_instruction_1.key = instruction.key1;
      temp_instruction_1.key1 = instruction.key;
      full_problem[instruction.key1].push_back(temp_instruction_1);

      auto temp_instruction_2 = instruction;
      temp_instruction_2.type = Type::reverse_between;
      temp_instruction_2.key = instruction.key2;
      temp_instruction_2.key1 = instruction.key;
      temp_instruction_2.key2 = instruction.key1;
      full_problem[instruction.key2].push_back(temp_instruction_2);
    }
  }
  return full_problem;
}

std::pair<int, int> FullProbResolveLocation(
    const std::string &key,
    const std::unordered_map<std::string, std::vector<Instruction>>
        &full_problem,
    const std::unordered_map<std::string, std::pair<int, int>> &locations) {
  if (locations.count(key) > 0)
    return locations.at(key);

  for (const auto &instruction : full_problem.at(key)) {
    if (instruction.type == Type::at) {
      return std::make_pair(instruction.x, instruction.y);
    } else if (instruction.type == Type::from) {
      if (locations.count(instruction.key1) == 0)
        continue;
      const auto &from_pt = locations.at(instruction.key1);
      const int x = instruction.x + from_pt.first;
      const int y = instruction.y + from_pt.second;
      return std::make_pair(x, y);
    } else if (instruction.type == Type::between) {
      if (locations.count(instruction.key1) == 0 ||
          locations.count(instruction.key2) == 0)
        continue;
      const auto &location_1 = locations.at(instruction.key1);
      const auto &location_2 = locations.at(instruction.key2);

      return std::make_pair((location_1.first + location_2.first) / 2,
                            (location_1.second + location_2.second) / 2);
    } else if (instruction.type == Type::reverse_from) {
      if (locations.count(instruction.key1) == 0)
        continue;
      const auto &from_pt = locations.at(instruction.key1);
      const int x = from_pt.first - instruction.x;
      const int y = from_pt.second - instruction.y;
      return std::make_pair(x, y);
    } else if (instruction.type == Type::reverse_between) {
      if (locations.count(instruction.key1) == 0 ||
          locations.count(instruction.key2) == 0)
        continue;
      const auto &location_1 = locations.at(instruction.key1);
      const auto &location_2 = locations.at(instruction.key2);

      return std::make_pair(2 * location_1.first - location_2.first,
                            2 * location_1.second - location_2.second);
    }
  }

  return invalid_location;
}

std::unordered_map<std::string, std::pair<int, int>> RetrieveAllLocation(
    const std::unordered_map<std::string, std::vector<Instruction>>
        &instructions) {

  std::unordered_map<std::string, std::string> all_keys_unique;
  std::vector<Instruction> all_instructions;
  for (const auto &[key, instruction] : instructions) {
    all_keys_unique[key] = key;
    for (const auto &ins : instruction) {
      if (ins.type == Type::from) {
        all_keys_unique[ins.key1] = ins.key1;
      } else if (ins.type == Type::between) {
        all_keys_unique[ins.key1] = ins.key1;
        all_keys_unique[ins.key2] = ins.key2;
      }
      auto identified_instruction = ins;
      identified_instruction.id = all_instructions.size();
      all_instructions.push_back(identified_instruction);
    }
  }

  std::cout << "Found: " << all_keys_unique.size()
            << " unique keys in instructions" << std::endl;
  std::cout << "Total instructions: " << all_instructions.size() << std::endl;

  std::unordered_map<std::string, std::vector<Instruction>> full_instructions =
      BuildFullInstructions(all_instructions);
  std::unordered_map<std::string, std::pair<int, int>> locations;

  for (int k = 0; k < 100; ++k) {
    // Solve possible location:
    for (const auto &key : all_keys_unique) {
      // Already solved
      if (locations.count(key.first))
        continue;
      const std::pair<int, int> resolved_location =
          FullProbResolveLocation(key.first, full_instructions, locations);
      if (IsLocationValid(resolved_location)) {
        locations[key.first] = resolved_location;
      }
    }

    // Remove fully processed instructions and recompute the problem
    int removed_instructions =
        RemoveResolvedInstructions(all_instructions, locations);
    full_instructions = BuildFullInstructions(all_instructions);
    std::cout << "Remaining instructions: " << all_instructions.size()
              << std::endl;

    if (removed_instructions == 0)
      break;
  }

  // Actually, let's solve it as a mathematical problem
  std::vector<std::string> id_to_key;
  std::unordered_map<std::string, int> key_to_id;
  int count = 0;
  for (const auto &key : all_keys_unique) {
    id_to_key.push_back(key.first);
    key_to_id[key.first] = count;
    count++;
  }

  std::vector<double> target_x, target_y;
  std::vector<Eigen::Triplet<double>> coefficients;
  for (const auto &instruction : all_instructions) {
    // One row per instruction, one column per key
    const int row = target_x.size();
    if (instruction.type == Type::at) {
      const int i = key_to_id.at(instruction.key);
      coefficients.push_back(Eigen::Triplet<double>(row, i, 1.0));
      target_x.push_back(instruction.x);
      target_y.push_back(instruction.y);
    } else if (instruction.type == Type::from) {
      const int i = key_to_id.at(instruction.key);
      const int j = key_to_id.at(instruction.key1);
      coefficients.push_back(Eigen::Triplet<double>(row, i, 1.0));
      coefficients.push_back(Eigen::Triplet<double>(row, j, -1.0));
      target_x.push_back(instruction.x);
      target_y.push_back(instruction.y);
    } else if (instruction.type == Type::between) {
      const int i = key_to_id.at(instruction.key);
      const int j = key_to_id.at(instruction.key1);
      const int k = key_to_id.at(instruction.key2);
      coefficients.push_back(Eigen::Triplet<double>(row, i, 1.0));
      coefficients.push_back(Eigen::Triplet<double>(row, j, -0.5));
      coefficients.push_back(Eigen::Triplet<double>(row, k, -0.5));
      target_x.push_back(0.0);
      target_y.push_back(0.0);
    }
  }

  // Resolved instructions were removed, so add the known locations as equations
  for (const auto &[key, location] : locations) {
    const int row = target_x.size();
    coefficients.push_back(Eigen::Triplet<double>(row, key_to_id.at(key), 1.0));
    target_x.push_back(location.first);
    target_y.push_back(location.second);
  }

  // A * X = Y, same matrix for both coordinates
  Eigen::SparseMatrix<double> A(target_x.size(), id_to_key.size());
  A.setFromTriplets(coefficients.begin(), coefficients.end());
  const Eigen::VectorXd Y_x =
      Eigen::Map<const Eigen::VectorXd>(target_x.data(), target_x.size());
  const Eigen::VectorXd Y_y =
      Eigen::Map<const Eigen::VectorXd>(target_y.data(), target_y.size());
  std::cout << "Linear system: " << A.rows() << " equations, " << A.cols()
            << " unknowns" << std::endl;

  // Normal equation: (A^T * A) * X = A^T * Y
  // A^T * A is singular (some points are undetermined), so it can't be
  // inverted: use conjugate gradient
  const Eigen::SparseMatrix<double> AtA = A.transpose() * A;
  Eigen::ConjugateGradient<Eigen::SparseMatrix<double>,
                           Eigen::Lower | Eigen::Upper>
      solver;
  solver.setTolerance(1e-12);
  solver.setMaxIterations(20000);
  solver.compute(AtA);
  const Eigen::VectorXd X_x = solver.solve(A.transpose() * Y_x);
  const bool x_solved = solver.info() == Eigen::Success;
  const Eigen::VectorXd X_y = solver.solve(A.transpose() * Y_y);
  const bool y_solved = solver.info() == Eigen::Success;
  if (!x_solved || !y_solved) {
    std::cerr << "Linear system did not converge" << std::endl;
    return locations;
  }

  for (int k = 0; k < id_to_key.size(); ++k) {
    locations[id_to_key[k]] =
        std::make_pair(static_cast<int>(std::round(X_x[k])),
                       static_cast<int>(std::round(X_y[k])));
  }

  return locations;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Provide input.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string filename(argv[1]);
  const std::unordered_map<std::string, std::vector<Instruction>> input =
      ParseInput(filename);

  if (input.empty()) {
    std::cerr << "Puzzle is empty" << std::endl;
    return EXIT_FAILURE;
  }

  FindShovelLocation(input);

  // A bit greedy, but we will retrieve the location of all keys one by one
  // It can be optimized
  std::unordered_map<std::string, std::pair<int, int>> locations =
      RetrieveAllLocation(input);

  if (locations.count(std::string("X")) > 0) {
    std::cout << "X location: " << locations.at(std::string("X")).first << ", "
              << locations.at(std::string("X")).second << std::endl;
  } else {
    std::cout << "Could not resolved X" << std::endl;
  }

  return EXIT_SUCCESS;
}
