#include "../../packaging/deskflow/WinLinkInputProfiles.h"
#include <cstdlib>
#include <iostream>
#include <limits>

static void check(bool value, const char *message)
{
  if (!value) { std::cerr << "FAIL: " << message << '\n'; std::exit(1); }
}

int main()
{
  winlink::InputProfiles profiles(R"({"slow":{"pointer":0.25,"scroll":0.5,"inertia":true},"fast":{"pointer":3,"scroll":2,"inertia":false}})");
  int x = 0, y = 0;
  for (int i = 0; i < 4; ++i) { auto delta = profiles.pointer("slow", 1, -1); x += delta.first; y += delta.second; }
  check(x == 1 && y == -1, "small moves retain fractional movement on both axes");
  check(profiles.pointer("fast", 2, -3) == std::pair<int32_t,int32_t>{6,-9}, "profiles are independent");
  check(profiles.pointer("local", 2, 3) == std::pair<int32_t,int32_t>{2,3}, "local/unconfigured computer unchanged");
  check(profiles.scroll("slow", 120, -120) == std::pair<int32_t,int32_t>{60,-60}, "both scroll axes use scroll speed");
  check(profiles.scroll("slow", 2, -2, true) == std::pair<int32_t,int32_t>{1,-1}, "native momentum is preserved and scaled");
  check(profiles.scroll("fast", 120, 120, true) == std::pair<int32_t,int32_t>{0,0}, "momentum never leaks to a different computer");
  check(profiles.scroll("fast", 120, 120) == std::pair<int32_t,int32_t>{240,240}, "new physical gesture still scrolls");
  check(profiles.scroll("fast", 120, 120, true) == std::pair<int32_t,int32_t>{0,0}, "inertia can be disabled per computer");
  profiles.endScroll();
  check(profiles.scroll("slow", 120, 120, true) == std::pair<int32_t,int32_t>{0,0}, "momentum stops after returning to local screen");
  winlink::InputProfiles invalid(R"({"pc":{"pointer":100,"scroll":-1}})");
  check(invalid.pointer("pc", 7, 8) == std::pair<int32_t,int32_t>{7,8}, "invalid multiplier falls back safely");
  auto extreme = profiles.pointer("fast", std::numeric_limits<int32_t>::max(), std::numeric_limits<int32_t>::min());
  check(extreme.first == INT32_MAX && extreme.second == INT32_MIN, "extreme input cannot overflow");
  winlink::InputProfiles mac(R"({"pc":{"mac_input":true,"pointer":1,"scroll":0.5}})");
  check(mac.scroll("pc",120,-120)==std::pair<int32_t,int32_t>{-60,-60},"Mac to Windows reverses horizontal convention only");
  check(mac.scroll("pc",20,-20,true)==std::pair<int32_t,int32_t>{-10,-10},"momentum uses the same horizontal convention");
  check(mac.pinchZoom("pc") && !profiles.pinchZoom("slow"),"pinch enabled only for a configured Mac-to-Windows target");
  winlink::InputProfiles off(R"({"pc":{"mac_input":true,"pinch_zoom":false}})");
  check(!off.pinchZoom("pc"),"pinch can be disabled independently");
  std::cout << "11 native scaling and inertia checks passed\n";
}
