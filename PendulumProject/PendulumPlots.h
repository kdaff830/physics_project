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

constexpr int CanvasW = 100;
constexpr int CanvasH = 100;
double graph_time_limit = 5.0;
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

Element Plot(const std::vector<double>& t, const std::vector<double>& y,
             const std::string& title, Scale& s) {

  auto fn = [&t, &y, &s](int width, int height) {
    std::vector<int> out(width, 0);
    if (y.empty()) return out;

    double tEnd = t.back();
    double tStart = std::max(t.front(), tEnd - graph_time_limit);
    size_t i0 = std::lower_bound(t.begin(), t.end(), tStart) - t.begin();

    auto [minIt, maxIt] = std::minmax_element(y.begin() + i0, y.end());
    Update(s, *minIt, *maxIt);

    size_t i = i0;
    for (int x = 0; x < width; ++x) {
      double tx = tStart + graph_time_limit * x / std::max(1, width - 1);
      if (tx > tEnd) break;
      while (i + 1 < t.size() && t[i + 1] <= tx) ++i;

      double v = (y[i] - s.lo) / (s.hi - s.lo);
      out[x] = std::clamp(static_cast<int>(v * (height - 1)), 0, height - 1);
    }
    return out;
  };

  return vbox({text(title + GetStringScale(s)) | bold, graph(fn) | flex}) | border;
}

Element PhaseTrajectory(const std::vector<double>& a, const std::vector<double>& w, Scale& sa, Scale& sw) {
  Canvas c(CanvasW, CanvasH);

  if (!a.empty()) {
    auto [aMin, aMax] = std::minmax_element(a.begin(), a.end());
    auto [wMin, wMax] = std::minmax_element(w.begin(), w.end());
    Update(sa, *aMin, *aMax);
    Update(sw, *wMin, *wMax);

    auto px = [&](double v) {
      return std::clamp(static_cast<int>((v - sa.lo) / (sa.hi - sa.lo) * (CanvasW - 1)), 0, CanvasW - 1);
    };

    auto py = [&](double v) {
      return std::clamp(static_cast<int>((1.0 - (v - sw.lo) / (sw.hi - sw.lo)) * (CanvasH - 1)), 0, CanvasH - 1);
    };

    c.DrawPointLine(0, py(0.0), CanvasW - 1, py(0.0), Color::GrayDark);
    c.DrawPointLine(px(0.0), 0, px(0.0), CanvasH - 1, Color::GrayDark);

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