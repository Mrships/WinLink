/*
 * WinLink per-computer input scaling for Deskflow 1.27.0.
 * SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception
 */
#pragma once

#include <QJsonDocument>
#include <QJsonObject>
#include <QString>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdlib>
#include <map>
#include <string>
#include <utility>

namespace winlink {

// Carry fractions between events: four 1-pixel moves at 0.25x still move one pixel.
// Each computer and each input axis has its own remainder.
class InputProfiles
{
public:
  explicit InputProfiles(const char *json)
  {
    const auto document = QJsonDocument::fromJson(json ? QByteArray(json) : QByteArray("{}"));
    const auto object = document.object();
    for (auto it = object.begin(); it != object.end(); ++it) {
      if (!it.value().isObject())
        continue;
      const auto profile = it.value().toObject();
      auto &p = m_profiles[it.key().toStdString()];
      p.pointer = multiplier(profile.value("pointer").toDouble(1.0));
      p.scroll = multiplier(profile.value("scroll").toDouble(1.0));
      p.inertia = profile.value("inertia").toBool(true);
      p.commandSwitch = profile.value("command_switch").toBool(false);
      p.macInput = profile.value("mac_input").toBool(false);
      p.pinchZoom = profile.value("pinch_zoom").toBool(true);
    }
  }

  std::pair<int32_t, int32_t> pointer(const std::string &name, int32_t x, int32_t y)
  {
    auto it = m_profiles.find(name);
    if (it == m_profiles.end())
      return {x, y};
    auto &p = it->second;
    return {scale(x, p.pointer, p.px), scale(y, p.pointer, p.py)};
  }

  std::pair<int32_t, int32_t> scroll(const std::string &name, int32_t x, int32_t y, bool momentum = false)
  {
    // Momentum belongs to the screen where the gesture started, never the next screen.
    if (momentum && name != m_scrollTarget)
      return {0, 0};
    if (!momentum)
      m_scrollTarget = name;
    auto it = m_profiles.find(name);
    if (it == m_profiles.end())
      return {x, y};
    auto &p = it->second;
    if (momentum && !p.inertia)
      return {0, 0};
    return {scale(x, p.macInput ? -p.scroll : p.scroll, p.sx), scale(y, p.scroll, p.sy)};
  }

  void endScroll() { m_scrollTarget.clear(); }

  bool commandSwitch(const std::string &name) const
  {
    const auto it = m_profiles.find(name);
    return it != m_profiles.end() && it->second.commandSwitch;
  }

  bool pinchZoom(const std::string &name) const
  {
    const auto it = m_profiles.find(name);
    return it != m_profiles.end() && it->second.macInput && it->second.pinchZoom;
  }

private:
  struct Profile
  {
    double pointer = 1.0, scroll = 1.0;
    bool inertia = true;
    bool commandSwitch = false;
    bool macInput = false, pinchZoom = true;
    double px = 0.0, py = 0.0, sx = 0.0, sy = 0.0;
  };
  std::map<std::string, Profile> m_profiles;
  std::string m_scrollTarget;

  static double multiplier(double value)
  {
    return std::isfinite(value) && value >= 0.25 && value <= 3.0 ? value : 1.0;
  }

  static int32_t scale(int32_t value, double multiplier, double &remainder)
  {
    const auto exact = static_cast<double>(value) * multiplier + remainder;
    // Bound conversion even if a malformed event supplies an extreme int32 value.
    const auto whole = std::clamp(std::trunc(exact), -2147483648.0, 2147483647.0);
    remainder = std::abs(exact - whole) < 1.0 ? exact - whole : 0.0;
    return static_cast<int32_t>(whole);
  }
};

inline InputProfiles &inputProfiles()
{
  static InputProfiles profiles(std::getenv("WINLINK_INPUT_PROFILES_V1"));
  return profiles;
}

} // namespace winlink
