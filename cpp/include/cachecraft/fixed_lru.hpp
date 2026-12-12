#pragma once
#include <array>
#include <cstddef>
#include <cstdint>
#include <cstring>
namespace cachecraft {
template<std::size_t N, std::size_t KeySize=32> class FixedLru {
 static_assert(N>0 && KeySize>1,"capacity and key size must be positive");
 struct Entry { char key[KeySize]{}; std::int64_t value=0; std::uint32_t age=0; bool used=false; };
 std::array<Entry,N> entries_{}; std::uint32_t clock_=0;
 static bool valid(const char* s){ if(!s||!*s)return false; for(std::size_t i=0;i<KeySize;++i)if(s[i]=='\\0')return true; return false; }
 Entry* find(const char* k){ for(auto& e:entries_) if(e.used&&std::strcmp(e.key,k)==0)return &e; return nullptr; }
 public:
 bool set(const char* k,std::int64_t v){ if(!valid(k))return false; Entry* e=find(k); if(!e){ for(auto& x:entries_)if(!x.used){e=&x;break;} }
 if(!e){e=&entries_[0];for(auto& x:entries_)if(x.age<e->age)e=&x;}
 std::strncpy(e->key,k,KeySize-1);e->key[KeySize-1]='\\0';e->value=v;e->used=true;e->age=++clock_;return true; }
 bool get(const char* k,std::int64_t& out){if(!valid(k))return false;Entry* e=find(k);if(!e)return false;e->age=++clock_;out=e->value;return true;}
 bool erase(const char* k){if(!valid(k))return false;Entry* e=find(k);if(!e)return false;e->used=false;e->key[0]='\\0';return true;}
 std::size_t size()const{std::size_t n=0;for(const auto& e:entries_)if(e.used)++n;return n;}
 void clear(){for(auto& e:entries_)e.used=false;clock_=0;}
};
}