#include <algorithm>
#include <chrono>
#include <ftxui/dom/elements.hpp>
#include <ftxui/screen/screen.hpp>
#include <ftxui/dom/canvas.hpp>
#include <iostream>
#include <string>
#include <thread>
#include <vector>

#include "PendulumProject.h"

using namespace ftxui;

constexpr int W = 100;
constexpr int H = 100;

struct Scale {
  double lo = -1.0;
  double hi = 1.0;
};

std::string GetStringScale(Scale& s) {
  return "[" + std::to_string(s.lo) + "; " + std::to_string(s.hi) + "]";
}

void Update(Scale& s, double minV, double maxV) {
  double margin = std::max((maxV - minV) * 0.1, 1e-6);
  double targetLo = minV - margin;
  double targetHi = maxV + margin;
  s.lo = (targetLo < s.lo) ? targetLo : s.lo + (targetLo - s.lo) * 0.05;
  s.hi = (targetHi > s.hi) ? targetHi : s.hi + (targetHi - s.hi) * 0.05;
}

Element Plot(const std::vector<double>& y, const std::string& title, Scale& s) {
  auto fn = [&y, &s](int width, int height) {
    std::vector<int> out(width, 0);
    int n = static_cast<int>(y.size());
    int count = std::min(n, width);
    if (count == 0) return out;

    auto [minIt, maxIt] = std::minmax_element(y.end() - count, y.end());
    Update(s, *minIt, *maxIt);
    for (int x = 0; x < count; ++x) {
      double t = (y[n - count + x] - s.lo) / (s.hi - s.lo);
      out[x] = std::clamp(static_cast<int>(t * (height - 1)), 0, height - 1);
    }
    return out;
  };

  return vbox({text(title + GetStringScale(s)) | bold, graph(fn) | flex}) |
         border;
}

Element PhaseTrajectory(const std::vector<double>& a, const std::vector<double>& w, Scale& sa, Scale& sw) {
  Canvas c(W, H);

  if (!a.empty()) {
    auto [aMin, aMax] = std::minmax_element(a.begin(), a.end());
    auto [wMin, wMax] = std::minmax_element(w.begin(), w.end());
    Update(sa, *aMin, *aMax);
    Update(sw, *wMin, *wMax);

    auto px = [&](double v) {
      return std::clamp(
          static_cast<int>((v - sa.lo) / (sa.hi - sa.lo) * (W - 1)), 0, W - 1);
    };

    auto py = [&](double v) {
      return std::clamp(
          static_cast<int>((1.0 - (v - sw.lo) / (sw.hi - sw.lo)) * (H - 1)), 0,
          H - 1);
    };

    c.DrawPointLine(0, py(0.0), W - 1, py(0.0), Color::GrayDark);
    c.DrawPointLine(px(0.0), 0, px(0.0), H - 1, Color::GrayDark);

    for (size_t i = 1; i < a.size(); ++i)
      c.DrawPointLine(px(a[i - 1]), py(w[i - 1]), px(a[i]), py(w[i]),
                      Color::Green);

    c.DrawPoint(px(a.back()), py(w.back()), true, Color::Red);
  }

  return vbox({text("Phase Trajectory") | bold,
               text("Angle: " + GetStringScale(sa)) | bold,
               text("Angle Velocity: " + GetStringScale(sw)) | bold,
               canvas(std::move(c))}) |
         border;
}