#include "../../packaging/deskflow/WinLinkEdgeResistance.h"
#include <cstdlib>
#include <iostream>
static void check(bool ok,const char *message) {if(!ok){std::cerr<<message<<'\n';std::exit(1);}}
int main() {
  winlink::EdgeResistance edge(60), off(0);
  check(off.allow(0,"a",0),"zero disables resistance");
  check(!edge.allow(1,"a:b",500),"fast approach never skips resistance on first contact");
  check(!edge.allow(1,"a:b",0),"waiting at the edge cannot switch");
  edge.motion(30,200);
  check(!edge.allow(1,"a:b",30),"parallel movement does not count toward outward distance");
  edge.motion(30,0);
  check(edge.allow(1,"a:b",30),"continued outward movement crosses threshold");
  edge.reset();
  check(!edge.allow(0,"b:a",100),"reverse crossing has independent resistance");
  check(!edge.allow(0,"b:a",40),"reverse crossing accumulates");
  edge.motion(1,0);
  check(!edge.allow(0,"b:a",30),"retreat resets pressure");
  check(!edge.allow(0,"b:c",100),"changed target cannot inherit pressure");
  edge.reset();
  for(int e=0;e<4;++e){check(!edge.allow(e,"pair",100),"every edge starts unarmed");check(edge.allow(e,"pair",60),"every edge has same threshold");}
  edge.reset();
  check(!edge.allow(1,"pair",0),"screen change clears distance");
  std::cout<<"Distance resistance: first contact, retreat, all edges, target changes and zero passed\n";
}
