/* SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception */
#pragma once
#include <cstdint>
#include <map>
#include <set>
#include <string>

namespace winlink {

// Deskflow protocol key IDs/masks. This adapter runs only for a Mac sharing with
// a Windows client whose existing Super/Control swap is enabled.
class MacShortcuts
{
  static constexpr uint32_t Tab = 0xef09, Alt = 0xefe9;
  static constexpr uint32_t SuperL = 0xefeb, SuperR = 0xefec;
  static constexpr uint32_t ShiftL = 0xefe1, ShiftR = 0xefe2;
  static constexpr uint32_t ShiftMask = 1, AltMask = 4, CommandMask = 16;
  // macOS key buttons are keycodes + 1 (< 256); keep injected slots separate.
  static constexpr uint16_t AltButton = 511, ShiftButton = 510;
  std::map<uint16_t, uint32_t> m_commands;
  std::map<uint16_t, bool> m_tabs;
  std::set<uint16_t> m_consumed;
  bool m_active = false, m_shift = false;

  static bool command(uint32_t id) { return id == SuperL || id == SuperR; }
  static bool shift(uint32_t id) { return id == ShiftL || id == ShiftR; }
  static uint32_t altMask(uint32_t mask) { return (mask & ~CommandMask) | AltMask; }

  template<class Client> void releaseTabs(Client &client, uint32_t mask)
  {
    for (const auto &[button, reverse] : m_tabs)
      client.keyUp(Tab, altMask(mask), button);
    m_tabs.clear();
    if (m_shift) client.keyUp(ShiftL, altMask(mask) & ~ShiftMask, ShiftButton);
    m_shift = false;
  }

  template<class Client> void syntheticShift(Client &client, bool needed, uint32_t mask, const std::string &lang)
  {
    if (needed == m_shift) return;
    if (needed) client.keyDown(ShiftL, altMask(mask) | ShiftMask, ShiftButton, lang);
    else client.keyUp(ShiftL, altMask(mask) & ~ShiftMask, ShiftButton);
    m_shift = needed;
  }

  template<class Client> void finish(Client &client, uint32_t mask, bool restore, const std::string &lang)
  {
    releaseTabs(client, mask);
    if (m_active) client.keyUp(Alt, mask & ~CommandMask, AltButton);
    m_active = false;
    if (restore) for (const auto &[button, id] : m_commands)
      client.keyDown(id, mask | CommandMask, button, lang);
  }

public:
  bool switching() const { return m_active; }
  template<class Client>
  bool down(Client &client, bool enabled, uint32_t id, uint32_t mask, uint16_t button, const std::string &lang)
  {
    if (!enabled) return false;
    if (command(id)) { m_commands[button] = id; return m_active; }
    // ANSI backtick/tilde is physical macOS keycode 50 (+1). Key IDs cover
    // ordinary layouts as well. Option/Control chords keep their original use.
    const bool grave = id == '`' || id == '~' || button == 51;
    if ((id == Tab || grave) && (mask & CommandMask) && !(mask & (2 | 4 | 8 | 32))) {
      if (!m_active) {
        for (const auto &[heldButton, heldID] : m_commands)
          client.keyUp(heldID, mask & ~CommandMask, heldButton);
        // Also clear a Control synthesized from a chord after entering a screen.
        client.keyDown(0xee07, CommandMask, 0, lang);
        client.keyDown(Alt, altMask(mask), AltButton, lang);
        m_active = true;
      }
      releaseTabs(client, mask);
      const bool reverse = grave || (mask & ShiftMask);
      syntheticShift(client, reverse && !(mask & ShiftMask), mask, lang);
      m_tabs[button] = grave;
      m_consumed.insert(button);
      client.keyDown(Tab, altMask(mask) | (reverse ? ShiftMask : 0), button, lang);
      return true;
    }
    if (m_active && shift(id)) {
      syntheticShift(client, false, mask, lang);
      client.keyDown(id, altMask(mask), button, lang);
      return true;
    }
    if (m_active) finish(client, mask, true, lang);
    return false;
  }

  template<class Client>
  bool up(Client &client, bool enabled, uint32_t id, uint32_t mask, uint16_t button)
  {
    if (m_consumed.erase(button)) {
      if (m_tabs.erase(button)) {
        client.keyUp(Tab, altMask(mask), button);
        syntheticShift(client, false, mask, "");
      }
      return true;
    }
    if (!enabled) return false;
    if (command(id)) {
      m_commands.erase(button);
      if (m_active) {
        if (m_commands.empty()) finish(client, mask, false, "");
        return true;
      }
    }
    if (m_active && shift(id)) { client.keyUp(id, altMask(mask), button); return true; }
    return false;
  }

  template<class Client>
  bool repeat(Client &client, uint32_t mask, int32_t count, uint16_t button, const std::string &lang)
  {
    if (!m_consumed.contains(button)) return false;
    if (m_active && m_tabs.contains(button)) {
      const bool reverse = m_tabs.at(button) || (mask & ShiftMask);
      syntheticShift(client, reverse && !(mask & ShiftMask), mask, lang);
      client.keyRepeat(Tab, altMask(mask) | (reverse ? ShiftMask : 0), count, button, lang);
    }
    return true;
  }

  template<class Client> void leave(Client &client)
  {
    finish(client, 0, false, "");
    m_commands.clear();
  }

  void disconnected() { m_commands.clear(); m_tabs.clear(); m_active = m_shift = false; }
};
} // namespace winlink
