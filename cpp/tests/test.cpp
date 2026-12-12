#include "cachecraft/fixed_lru.hpp"
#include <cassert>
#include <cstdint>
int main(){cachecraft::FixedLru<2> c;std::int64_t v=0;
 assert(!c.set(nullptr,1));assert(!c.set("",1));assert(c.set("a",1));assert(c.set("b",2));
 assert(c.get("a",v)&&v==1);assert(c.set("c",3));assert(c.get("a",v)&&v==1);assert(!c.get("b",v));
 assert(c.erase("a"));assert(!c.erase("a"));assert(c.size()==1);c.clear();assert(c.size()==0);
 assert(!c.get("this-key-is-far-too-long-for-the-fixed-key-buffer",v));return 0;}