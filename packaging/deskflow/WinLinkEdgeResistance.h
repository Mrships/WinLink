/* SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception */
#pragma once
#include <array>
#include <algorithm>
#include <cstdlib>
#include <string>

namespace winlink {
// Distances are input-motion pixels, independent of the remote pointer speed.
// First contact arms an edge; only subsequent outward motion counts. No timer.
class EdgeResistance {
  struct Edge { std::string target; double distance = 0; bool armed = false; };
  std::array<Edge, 4> m_edges{};
  int m_threshold;
public:
  explicit EdgeResistance(int threshold) : m_threshold(std::clamp(threshold, 0, 300)) {}
  static int environment() {
    const char *value = std::getenv("WINLINK_EDGE_DISTANCE_V1");
    if (!value || !*value) return 0;
    char *end = nullptr; const long n = std::strtol(value, &end, 10);
    return end && !*end && n >= 0 && n <= 300 ? static_cast<int>(n) : 0;
  }
  void reset() { m_edges = {}; }
  // Edges: left, right, top, bottom. Retreat immediately cancels pressure.
  void motion(double dx, double dy) {
    if (dx > 0) m_edges[0] = {};
    if (dx < 0) m_edges[1] = {};
    if (dy > 0) m_edges[2] = {};
    if (dy < 0) m_edges[3] = {};
  }
  bool allow(int edge, const std::string &target, double outward) {
    if (m_threshold == 0) return true;
    if (edge < 0 || edge > 3) return false;
    auto &e = m_edges[edge];
    if (!e.armed || e.target != target) { e = {target, 0, true}; return false; }
    e.distance = std::clamp(e.distance + std::max(0.0, outward), 0.0, 300.0);
    return e.distance >= m_threshold;
  }
};
}
