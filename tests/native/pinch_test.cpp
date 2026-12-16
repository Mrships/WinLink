#include "../../packaging/deskflow/WinLinkPinch.h"
#include <cstdlib>
#include <iostream>
#include <limits>
#include <vector>
struct Action { char kind; uint32_t key, mask; int value; };
struct Client {
  std::vector<Action> actions;
  void keyDown(uint32_t key,uint32_t mask,uint16_t,const std::string &) {actions.push_back({'d',key,mask,0});}
  void keyUp(uint32_t key,uint32_t mask,uint16_t) {actions.push_back({'u',key,mask,0});}
  void mouseWheel(int x,int y) {actions.push_back({'w',0,static_cast<uint32_t>(x),y});}
};
static void check(bool v,const char *text) {if(!v){std::cerr<<"FAIL: "<<text<<'\n';std::exit(1);}}
int main() {
  winlink::Pinch p;
  check(p.update("pc",0,1,1,true)==0,"begin gesture does not zoom");
  check(p.update("pc",0.04,4,1.01,true)==0 && p.update("pc",0.04,4,1.02,true)==0,"small increments accumulate");
  check(p.update("pc",0.04,4,1.03,true)==1,"spread generates zoom-in step");
  check(p.update("pc",-0.12,4,1.11,true)==-1,"closing fingers generates zoom-out step");
  check(p.update("pc",0.8,4,1.12,true)==0,"fast burst waits rather than jumping multiple zoom levels");
  check(p.update("other",0.5,4,1.20,true)==0,"gesture cannot leak across computers");
  check(p.update("pc",0.5,4,1.21,true)==0,"returning mid-gesture remains blocked");
  p.update("pc",0,8,1.22,true);
  check(p.update("pc",0.1,1,2,true)==1,"next gesture starts independently");
  check(p.update("pc",0.1,16,2.01,true)==0,"cancel does not emit zoom");
  check(p.update("pc",0.1,4,2.02,true)==0,"cancelled stream cannot restart without begin");
  check(p.update("pc",0.2,1,3,false)==0 && p.update("pc",0.2,4,3.01,true)==0,"disabled gesture stays disabled through its end");
  p.update("pc",0,8,3.02,true);
  check(p.update("pc",std::numeric_limits<double>::quiet_NaN(),1,4,true)==0,"NaN does not poison state");
  check(p.update("pc",0.1,1,5,true)==1,"valid gesture works after invalid input");
  p.reset(); check(p.update("pc",0.2,4,6,true)==0,"screen exit drops an unfinished gesture");
  check(p.update("pc",0.06,0,7,true)==0 && p.update("pc",0.06,0,7.1,true)==1,"phase-less gestures accumulate");
  check(p.update("pc",0.04,0,8,true)==0,"phase-less gestures reset after idle gap");
  p.reset();
  check(p.update("pc",0.8,1,10,true)==1,"even a large first event emits one level");
  check(p.update("pc",0.2,4,10.01,true)==0,"adjacent events are paced");
  check(p.update("pc",0.01,4,10.08,true)==1,"continued motion advances one level after the interval");
  check(p.update("pc",-0.03,4,10.16,true)==0,"reversal clears pending outward zoom");
  check(p.update("pc",-0.08,4,10.17,true)==-1,"reversal responds in its own direction");
  p.update("pc",0,8,10.18,true);
  check(p.update("pc",0,4,11,true)==0,"no deferred zoom after lifting");
  Client c;
  winlink::Pinch::emit(c,1,true,false);
  check(c.actions.size()==3 && c.actions[0].kind=='d' && c.actions[0].key==0xefeb && c.actions[0].mask==16,"Mac mode emits the key that Windows translates to Control");
  check(c.actions[1].kind=='w' && c.actions[1].value==120 && c.actions[1].mask==0 && c.actions[2].kind=='u',"zoom uses only vertical wheel and releases injected modifier");
  c.actions.clear(); winlink::Pinch::emit(c,-1,false,false);
  check(c.actions[0].key==0xefe3 && c.actions[0].mask==2 && c.actions[1].value==-120,"Windows mode emits ordinary Control with zoom-out wheel");
  c.actions.clear(); winlink::Pinch::emit(c,1,true,true);
  check(c.actions.size()==1 && c.actions[0].kind=='w',"physical Control is never released by pinch handling");
  std::cout<<"Pinch lifecycle, direction, bounds and key-release checks passed\n";
}
