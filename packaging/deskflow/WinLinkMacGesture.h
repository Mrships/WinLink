/* SPDX-License-Identifier: GPL-2.0-only WITH LicenseRef-OpenSSL-Exception */
#pragma once
#import <AppKit/NSEvent.h>
#include <CoreGraphics/CoreGraphics.h>
#include <cmath>

namespace winlink {
struct Magnify { double delta = 0, time = 0; unsigned phase = 0; };
inline bool readMagnify(CGEventRef event, Magnify &out)
{
  if (!event) return false;
  @autoreleasepool {
    @try {
      NSEvent *native = [NSEvent eventWithCGEvent:event];
      if (!native || native.type != NSEventTypeMagnify) return false;
      out.delta = native.magnification;
      out.phase = static_cast<unsigned>(native.phase);
      out.time = native.timestamp;
      return std::isfinite(out.delta) && std::isfinite(out.time);
    } @catch (NSException *exception) { (void)exception; return false; }
  }
}
} // namespace winlink
