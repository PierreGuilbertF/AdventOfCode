#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

inline bool
IsFresh(const std::pair<unsigned long long, unsigned long long> &range,
        unsigned long long id) {
  return (id >= range.first && id <= range.second);
}

bool IsFresh(
    const std::vector<std::pair<unsigned long long, unsigned long long>>
        &ranges,
    unsigned long long id) {
  for (const auto &range : ranges) {
    if (IsFresh(range, id))
      return true;
  }
  return false;
}

void MergeRanges(
    std::vector<std::pair<unsigned long long, unsigned long long>>
        &merged_ranges,
    const std::pair<unsigned long long, unsigned long long> &range) {
  int left_part_idx = -1;
  int right_part_idx = -1;
  for (int k = 0; k < merged_ranges.size(); ++k) {
    auto &merge_range = merged_ranges[k];
    if (IsFresh(merge_range, range.first))
      left_part_idx = k;
    if (IsFresh(merge_range, range.second))
      right_part_idx = k;
  }

  // No overlap
  if (left_part_idx == -1 && right_part_idx == -1) {
    merged_ranges.push_back(range);
    return;
  }

  // Only left part is in a range, so extend right to new value
  if (left_part_idx != -1 && right_part_idx == -1) {
    merged_ranges[left_part_idx].second = range.second;
    return;
  }

  // Only the right part is in range, extend the lest to new value
  if (left_part_idx == -1 && right_part_idx != -1) {
    merged_ranges[right_part_idx].first = range.first;
    return;
  }

  // Both are within a range
  if (left_part_idx != -1 && right_part_idx != -1) {
    // If they are both in the same range, nothing to do
    if (left_part_idx == right_part_idx)
      return;

    // Other wise, merge the two range
    std::pair<unsigned long long, unsigned long long> new_range =
        std::make_pair(merged_ranges[left_part_idx].first,
                       merged_ranges[right_part_idx].second);
    merged_ranges.push_back(new_range);

    // cancel the previous ones:
    merged_ranges[left_part_idx].first = 0;
    merged_ranges[left_part_idx].second = 0;
    merged_ranges[right_part_idx].first = 0;
    merged_ranges[right_part_idx].second = 0;
  }

  return;
}

int main(int argc, char **argv) {
  // Read the file
  std::ifstream input_file("5/input.txt");
  if (!input_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return EXIT_FAILURE;
  }

  // Load the instructions
  std::vector<std::pair<unsigned long long, unsigned long long>> ranges;
  std::vector<unsigned long long> ids;
  std::string line;
  bool readingRanges = true;
  while (std::getline(input_file, line)) {
    if (line.empty()) {
      readingRanges = false;
      continue;
    }

    if (readingRanges) {
      unsigned long long a, b;
      char dash;
      std::istringstream iss(line);
      if (iss >> a >> dash >> b && dash == '-') {
        ranges.emplace_back(a, b);
      }
    } else {
      // Format: n
      unsigned long long v;
      std::istringstream iss(line);
      if (iss >> v) {
        ids.push_back(v);
      }
    }
  }

  int num_fresh = 0;
  for (const auto &id : ids) {
    if (IsFresh(ranges, id))
      num_fresh++;
  }
  std::cout << "We have: " << num_fresh << " ingredients" << std::endl;

  std::vector<std::pair<unsigned long long, unsigned long long>> merged_ranges;
  for (const auto &range : ranges) {
    MergeRanges(merged_ranges, range);

    // std::cout << "New Ranges: " << std::endl;
    for (const auto &tmp : merged_ranges)
      std::cout << tmp.first << " - " << tmp.second << std::endl;
  }

  unsigned long long num_ok = 0;
  for (const auto &range : merged_ranges) {
    if (range.first == 0 && range.second == 0)
      continue;
    num_ok += range.second - range.first + 1;
  }
  std::cout << "Total: " << num_ok << std::endl;

  return EXIT_SUCCESS;
}