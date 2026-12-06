#include <algorithm>
#include <chrono>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "PendulumProject.h"

using namespace ftxui;

struct Scale {
  double lo = -1.0;
  double hi = 1.0;
};

Element Plot(const std::vector<double>& y, const std::string& title, Scale& s) {
  auto fn = [&y, &s](int width, int height) {
    std::vector<int> out(width, 0);
    int n = static_cast<int>(y.size());
    int count = std::min(n, width);
    if (count == 0) return out;

    auto [minIt, maxIt] = std::minmax_element(y.end() - count, y.end());
    double margin = std::max((*maxIt - *minIt) * 0.1, 1e-6);
    double targetLo = *minIt - margin;
    double targetHi = *maxIt + margin;

    s.lo = (targetLo < s.lo) ? targetLo : s.lo + (targetLo - s.lo) * 0.05;
    s.hi = (targetHi > s.hi) ? targetHi : s.hi + (targetHi - s.hi) * 0.05;

    for (int x = 0; x < count; ++x) {
      double t = (y[n - count + x] - s.lo) / (s.hi - s.lo);
      out[x] = std::clamp(static_cast<int>(t * (height - 1)), 0, height - 1);
    }
    return out;
  };

  return vbox({text(title + "[" + std::to_string(s.lo) + "; " +
                    std::to_string(s.hi) + "]") |
                   bold,
               graph(fn) | flex}) |
         border;
}