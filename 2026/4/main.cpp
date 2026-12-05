#include <fstream>
#include <iostream>
#include <sstream>

const std::vector<char> values = {'r', 'o', 'y', 'g', 'b', 'v'};

std::vector<std::string> ParseBarCodes(const std::string &filename) {
  std::ifstream file(filename);
  std::string line;
  std::vector<std::string> barcodes;

  if (!file.is_open()) {
    std::cerr << "Could not parse input: " << filename << std::endl;
    return barcodes;
  }

  while (std::getline(file, line)) {
    barcodes.push_back(line);
  }

  return barcodes;
}

void PrintPuzzle(const std::vector<std::string> &barcodes) {
  std::stringstream ss;
  for (const auto &barcode : barcodes) {
    ss << barcode << std::endl;
  }

  std::cout << "Puzzle: " << std::endl << ss.str();
}

bool CheckAndUpdatePattern(const std::string &barcode, std::string &pattern,
                           int first_position) {
  for (int k = 0; k < pattern.size(); ++k) {
    const int i = first_position + k;
    if (i >= barcode.size())
      break;

    if (pattern[k] == '?') {   // We still have a joker here
      if (barcode[i] == '?') { // code is also joker just continue
        continue;
      } else {                   // replace joker by the value of the code
        pattern[k] = barcode[i]; // won't be a joker anymore
        continue;
      }
    } else {                                               // No joker here
      if (barcode[i] == '?' || barcode[i] == pattern[k]) { // We are good
        continue;
      } else { // Does not match, we can stop here
        return false;
      }
    }
  }
  return true;
}

void FindLowestCost(const std::vector<std::string> &barcodes) {
  int solution = 0;
  for (const auto &barcode : barcodes) {
    std::cout << "===========================" << std::endl;
    std::cout << "Processing barcode: " << barcode << std::endl;

    bool found = false;
    for (int code_length = 1; code_length <= barcode.size(); code_length++) {
      // Initialize the pattern
      std::string pattern;
      for (int k = 0; k < code_length; ++k) {
        pattern.push_back(barcode[k]);
      }

      // iterate where the pattern fit
      bool is_minimal = true;
      for (int first_position = code_length; first_position < barcode.size();
           first_position += code_length) {
        if (!CheckAndUpdatePattern(barcode, pattern, first_position)) {
          is_minimal = false;
          break;
        }
      }

      if (is_minimal) {
        solution += code_length;
        std::cout << "Lowest cost: " << code_length
                  << " reached with: " << pattern << std::endl;
        found = true;
        break;
      }
    }
    if (!found) {
      std::cerr << "SHOULD NOT HAPPENED" << std::endl;
    }
  }

  std::cout << "Finale solution is: " << solution << std::endl;
}

std::vector<std::string>
MergeBarecode(const std::vector<std::string> &barcodes) {
  std::vector<std::string> merged;
  std::stringstream ss;
  for (const auto &barcode : barcodes) {
    ss << barcode;
  }
  merged.push_back(ss.str());
  return merged;
}

int main(int argc, char **argv) {
  if (argc != 2) {
    std::cerr << "Provide input.txt" << std::endl;
    return EXIT_FAILURE;
  }

  const std::string filename(argv[1]);
  const std::vector<std::string> barcodes_list = ParseBarCodes(filename);
  if (barcodes_list.size() == 0) {
    std::cerr << "Puzzle is empty" << std::endl;
    return EXIT_FAILURE;
  }

  FindLowestCost(barcodes_list);

  const std::vector<std::string> merged_barcode = MergeBarecode(barcodes_list);

  std::cout << "Now running on: " << merged_barcode[0] << std::endl;
  FindLowestCost(merged_barcode);

  return EXIT_SUCCESS;
}
