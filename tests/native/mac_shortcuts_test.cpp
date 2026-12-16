#include "../../packaging/deskflow/WinLinkMacShortcuts.h"
#include <cstdlib>
#include <iostream>
#include <vector>

struct Action { char kind; uint32_t key, mask; uint16_t button; int count; };
struct Client {
  std::vector<Action> actions;
  void keyDown(uint32_t k, uint32_t m, uint16_t b, const std::string &) { actions.push_back({'d', k, m, b, 1}); }
  void keyUp(uint32_t k, uint32_t m, uint16_t b) { actions.push_back({'u', k, m, b, 1}); }
  void keyRepeat(uint32_t k, uint32_t m, int n, uint16_t b, const std::string &) { actions.push_back({'r', k, m, b, n}); }
};
static void check(bool value, const char *message) {
  if (!value) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}
static constexpr uint32_t Cmd=0xefeb, RightCmd=0xefec, Tab=0xef09, Alt=0xefe9, Shift=0xefe1;

int main() {
  Client c; winlink::MacShortcuts keys;
  check(!keys.down(c,true,Cmd,16,56,"en"), "Command initially retains existing Control translation");
  check(!keys.down(c,true,'c',16,9,"en"), "Command-C remains unchanged");
  check(keys.down(c,true,Tab,16,49,"en"), "Command-Tab is intercepted");
  check(c.actions.front().kind=='u' && c.actions.front().key==Cmd, "release mapped Control before opening app switcher");
  check(c.actions.back().key==Tab && c.actions.back().mask==4, "forward sends Alt-Tab without Control/Super");
  check(keys.repeat(c,16,3,49,"en") && c.actions.back().count==3, "held Tab repeats through app switcher");
  keys.up(c,true,Tab,16,49);
  check(c.actions.back().key==Tab, "releasing Tab keeps Alt held for cycling");
  keys.down(c,true,'`',16,51,"en");
  check(c.actions.back().key==Tab && c.actions.back().mask==5, "Command-backtick sends Alt-Shift-Tab");
  keys.up(c,true,'`',16,51);
  check(c.actions.back().key==Shift && c.actions.back().kind=='u', "synthetic Shift is released after reverse step");
  keys.down(c,true,'~',17,51,"en");
  check(c.actions.back().mask==5, "tilde with physical Shift also reverses");
  keys.up(c,true,'~',17,51);
  keys.up(c,true,Cmd,0,56);
  check(c.actions.back().key==Alt && c.actions.back().kind=='u', "releasing Command selects app and releases Alt");
  check(!keys.down(c,true,'v',0,10,"en"), "ordinary typing has no modifier leak");

  keys.down(c,true,Cmd,16,56,"en"); keys.down(c,true,Tab,16,49,"en"); keys.up(c,true,Tab,16,49);
  check(!keys.down(c,true,'c',16,9,"en"), "copy chord passes through after app switching without releasing Command");
  check(c.actions.back().key==Cmd && c.actions.back().kind=='d', "restore Command-to-Control before copy");
  keys.up(c,true,Cmd,0,56);
  check(!keys.down(c,false,Cmd,16,56,"en") && !keys.down(c,false,Tab,16,49,"en"), "disabled/local/non-Windows mapping passes through");
  check(!keys.down(c,true,Tab,20,49,"en"), "Option-Command-Tab is not stolen");

  winlink::MacShortcuts dual;
  dual.down(c,true,Cmd,16,56,"en"); dual.down(c,true,RightCmd,16,55,"en"); dual.down(c,true,Tab,16,49,"en");
  auto count=c.actions.size(); dual.up(c,true,Cmd,16,56);
  check(c.actions.size()==count, "both Command keys: releasing one keeps app switcher open");
  dual.up(c,true,RightCmd,0,55);
  check(c.actions.back().key==Alt && c.actions.back().kind=='u', "last Command releases Alt");
  count=c.actions.size();
  check(dual.up(c,false,Tab,0,49) && c.actions.size()==count, "late physical key-up is consumed after a forced release");

  winlink::MacShortcuts focus;
  focus.down(c,true,Cmd,16,56,"en"); focus.down(c,true,'`',16,51,"en"); focus.leave(c);
  check(c.actions.back().key==Alt && c.actions.back().kind=='u', "leaving screen releases injected modifiers");
  check(focus.up(c,false,'`',0,51), "old screen key-up cannot reach next screen");
  winlink::MacShortcuts layout;
  layout.down(c,true,Cmd,16,56,"en"); layout.down(c,true,0x00b7,16,51,"en");
  check(c.actions.back().key==Tab && c.actions.back().mask==5, "physical backtick key works with another input layout");
  layout.disconnected();
  check(!layout.down(c,false,Tab,0,49,"en"), "disconnect clears switching state");
  std::cout << "22 Command shortcut lifecycle checks passed\n";
}
