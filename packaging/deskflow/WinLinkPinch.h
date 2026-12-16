/* SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception */
#pragma once
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <string>

namespace winlink {
class Pinch
{
  std::string m_target;
  double m_remainder = 0, m_last = 0;
  bool m_active = false, m_blocked = false;
public:
  // NSEventPhase: began=1, changed=4, ended=8, cancelled=16. Magnification
  // is a relative change, accumulated separately from ordinary scroll speed.
  int update(const std::string &target, double delta, unsigned phase, double time, bool enabled)
  {
    if (phase & 16) { reset(); return 0; }
    if (!std::isfinite(delta) || !std::isfinite(time)) return 0;
    if ((phase & 1) || (phase == 0 && (!m_active || time - m_last > 0.3))) {
      m_target = target; m_remainder = 0; m_active = true; m_blocked = !enabled;
    }
    if (!m_active) return 0;
    m_last = time;
    if (target != m_target || !enabled) m_blocked = true;
    int steps = 0;
    if (!m_blocked && std::abs(delta) <= 1.0) {
      const auto exact = m_remainder + delta / 0.10;
      const auto whole = std::trunc(exact + std::copysign(1e-9, exact));
      steps = static_cast<int>(std::clamp(whole, -3.0, 3.0));
      m_remainder = exact - whole;
    }
    if (phase & 8) reset();
    return steps;
  }
  void reset() { m_target.clear(); m_remainder = m_last = 0; m_active = m_blocked = false; }

  template<class Client>
  static void emit(Client &client, int steps, bool swapped, bool controlAlreadyHeld)
  {
    if (!steps) return;
    // Windows clients translate Super to Control in Mac shortcut mode.
    const uint32_t key = swapped ? 0xefeb : 0xefe3, mask = swapped ? 16 : 2;
    if (!controlAlreadyHeld) client.keyDown(key, mask, 509, "");
    try { client.mouseWheel(0, steps * 120); }
    catch (...) {
      if (!controlAlreadyHeld) try { client.keyUp(key, 0, 509); } catch (...) {}
      throw;
    }
    if (!controlAlreadyHeld) client.keyUp(key, 0, 509);
  }
};
} // namespace winlink
