#include "../../packaging/deskflow/WinLinkMacGesture.h"
#include <cstdlib>
#include <iostream>
static void check(bool v,const char *message) {if(!v){std::cerr<<"FAIL: "<<message<<'\n';std::exit(1);}}
int main() {
  @autoreleasepool {
    winlink::Magnify out;
    check(!winlink::readMagnify(nullptr,out),"null event is ignored");
    auto scroll=CGEventCreateScrollWheelEvent(nullptr,kCGScrollEventUnitLine,1,1);
    check(!winlink::readMagnify(scroll,out),"ordinary two-finger scrolling is never recognized as pinch");
    CFRelease(scroll);
    // Synthetic data only: no events are posted to the desktop. The test uses
    // WebKit's gesture encoding (gesture type 29, HID zoom 8, zoom field 113).
    auto event=CGEventCreate(nullptr);
    CGEventSetType(event,static_cast<CGEventType>(29));
    CGEventSetIntegerValueField(event,static_cast<CGEventField>(110),8);
    CGEventSetDoubleValueField(event,static_cast<CGEventField>(113),0.25);
    CGEventSetTimestamp(event,1000000000);
    check(winlink::readMagnify(event,out),"session gesture decodes as native magnification");
    check(std::abs(out.delta-0.25)<0.0001,"spread direction and magnitude are preserved");
    CGEventSetDoubleValueField(event,static_cast<CGEventField>(113),-0.2);
    check(winlink::readMagnify(event,out) && out.delta<0,"pinch-close retains negative magnification");
    CFRelease(event);
    std::cout<<"Native macOS gesture decoding checks passed\n";
  }
}
