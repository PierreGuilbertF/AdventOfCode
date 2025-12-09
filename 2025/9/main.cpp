#include <eigen3/Eigen/Dense>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <vector>

bool IsInside(const std::pair<int, int> &p1, const std::pair<int, int> &p2,
              const std::vector<std::pair<int, int>> &positions) {
  const double min_x = std::min(p1.first, p2.first);
  const double max_x = std::max(p1.first, p2.first);
  const double min_y = std::min(p1.second, p2.second);
  const double max_y = std::max(p1.second, p2.second);

  std::vector<Eigen::Vector2d> corners = {
      Eigen::Vector2d(min_x, min_y), Eigen::Vector2d(min_x, max_y),
      Eigen::Vector2d(max_x, max_y), Eigen::Vector2d(max_x, min_y)};

  for (const auto &corner : corners) {
    double angle = 0.0;
    bool is_corner_part_of_positions = false;
    for (int i = 0; i < positions.size(); ++i) {
      Eigen::Vector2d x =
          Eigen::Vector2d(positions[i].first, positions[i].second) - corner;
      Eigen::Vector2d y =
          Eigen::Vector2d(positions[(i + 1) % positions.size()].first,
                          positions[(i + 1) % positions.size()].second) -
          corner;
      const double norm_1 = x.norm();
      const double norm_2 = y.norm();
      if (norm_1 < 1e-3 || norm_2 < 1e-3) {
        is_corner_part_of_positions = true;
      }
      x = x / norm_1;
      y = y / norm_2;
      const double cos_dtheta = x.dot(y);
      const double sin_dtheta = x(0) * y(1) - x(1) * y(0);
      const double dtheta = std::atan2(sin_dtheta, cos_dtheta);
      angle += dtheta;
    }
    if (is_corner_part_of_positions)
      continue;
    angle = std::abs(angle) / M_PI * 180.0;
    if (angle < 1e-3)
      return false;
  }
  return true;
}

bool DoesIntersect(const std::pair<int, int> &p1, const std::pair<int, int> &p2,
                   const std::vector<std::pair<int, int>> &positions) {
  const double min_x = std::min(p1.first, p2.first);
  const double max_x = std::max(p1.first, p2.first);
  const double min_y = std::min(p1.second, p2.second);
  const double max_y = std::max(p1.second, p2.second);

  std::vector<Eigen::Vector2d> corners = {
      Eigen::Vector2d(min_x, min_y), Eigen::Vector2d(min_x, max_y),
      Eigen::Vector2d(max_x, max_y), Eigen::Vector2d(max_x, min_y)};

  for (int i = 0; i < corners.size(); ++i) {
    const Eigen::Vector2d direction =
        (corners[(i + 1) % corners.size()] - corners[i]).normalized();
    const Eigen::Vector2d position = corners[i];
    for (int j = 0; j < positions.size(); ++j) {
      const Eigen::Vector2d x(positions[j].first, positions[j].second);
      const Eigen::Vector2d y(positions[(j + 1) % positions.size()].first,
                              positions[(j + 1) % positions.size()].second);
      const Eigen::Vector2d direction2 = (y - x).normalized();
      const Eigen::Vector2d position2 = x;
      const double sin_angle =
          (direction(0) * direction2(1) - direction(1) * direction2(0));
      // almost parallel, no intersection
      if (std::abs(sin_angle) < 1e-3)
        continue;
      Eigen::Matrix2d m;
      m.col(0) = -(corners[(i + 1) % corners.size()] - corners[i]); // same
      m.col(1) = (y - x); // not normalized so that curvilinear absicce is
                          // between 0 and 1 if in segment
      Eigen::Vector2d P2P1 = position2 - position;
      Eigen::Vector2d lambdas = m.inverse() * P2P1;

      // If between 0 and 1 it intersect in the segment return true
      if (lambdas(0) > 0.0 && lambdas(0) < 1.0 && lambdas(1) > 0.0 &&
          lambdas(1) < 1) {
        return true;
      }
    }
  }

  return false;
}

int main(int argc, char **argv) {
  // Read the file
  std::ifstream input_file("9/input.txt");
  if (!input_file.is_open()) {
    std::cerr << "Could not open file" << std::endl;
    return EXIT_FAILURE;
  }

  // Load the instructions
  std::vector<std::pair<int, int>> positions;
  std::string line;
  while (std::getline(input_file, line)) {
    if (line.empty())
      continue;
    std::stringstream ss(line);
    int a, b;
    char comma;
    ss >> a >> comma >> b;
    if (ss && comma == ',') {
      positions.emplace_back(a, b);
    } else {
      std::cerr << "Format invalide: " << line << std::endl;
    }
  }

  // Affichage pour vérifier
  for (const auto &p : positions) {
    std::cout << p.first << " " << p.second << "\n";
  }

  std::vector<unsigned long long> areas;
  int total_possibilities = 0;
  int total_possibilities_corner_inside = 0;
  int total_possibilities_corner_inside_no_intersection = 0;
  for (int i = 0; i < positions.size() - 1; ++i) {
    for (int j = i + 1; j < positions.size(); ++j) {
      unsigned long long x_width = static_cast<unsigned long long>(
          1 + std::abs(positions[i].first - positions[j].first));
      unsigned long long y_width = static_cast<unsigned long long>(
          1 + std::abs(positions[i].second - positions[j].second));

      // enqueu only if valid
      total_possibilities++;
      if (!IsInside(positions[i], positions[j], positions))
        continue;
      total_possibilities_corner_inside++;
      if (DoesIntersect(positions[i], positions[j], positions))
        continue;
      total_possibilities_corner_inside_no_intersection++;

      areas.push_back(x_width * y_width);
    }
  }
  std::sort(areas.begin(), areas.end());

  std::cout << "total possibilities: " << total_possibilities << std::endl;
  std::cout << "total possibilities corners inside: "
            << total_possibilities_corner_inside << std::endl;
  std::cout << "total possibilities corners inside and no intersection: "
            << total_possibilities_corner_inside_no_intersection << std::endl;
  for (const auto &area : areas) {
    std::cout << "Area: " << area << std::endl;
  }

  return EXIT_SUCCESS;
}