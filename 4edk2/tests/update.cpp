#include "../src/app/update.h"
#include <cassert>
#include <fstream>
#include <iterator>
using namespace core;

int main(int argc, char **argv)
{
  assert(argc == 4 || argc == 5);
  std::ifstream f(argv[1]);
  std::string text((std::istreambuf_iterator<char>(f)), {});
  Release r;
  assert(ParseRelease(text, r));
  assert(r.name == (argc == 5 ? argv[4] : r.tag));
  assert(VersionCode("1.21") > VersionCode("1.20"));
  assert(VersionCode("1.05") > 0 && VersionCode("1.05b") > VersionCode("1.05") - 99);
  const char *order[] = {"1.04", "1.05b", "1.05b2", "1.05b10", "1.05", "1.06b", "1.06"};
  for (int i = 1; i < 7; ++i) assert(VersionCode(order[i]) > VersionCode(order[i-1]));
  assert(VersionCode("1.05b1") == VersionCode("1.05b"));
  for (const char *bad : {"1.05b0", "1.05b02", "1.05b99", "1.05bb", "1.05b2x", "b", "1.05c"}) assert(VersionCode(bad) < 0);
  {
    const size_t a = text.find(' ') + 1, b = text.find(' ', a);
    auto with = [&](const std::string &tag) { return text.substr(0, a) + tag + text.substr(b); };
    Release q;
    const std::string base = BaseVersion(r.version);
    assert(ParseRelease(with("v1.0.6"), q) && q.version == base);
    assert(ParseRelease(with("v1.0.6b"), q) && q.version == base + "b" && q.tag == "v1.0.6b");
    assert(ParseRelease(with("v1.0.6b2"), q) && q.version == base + "b2" && BaseVersion(q.version) == base);
  }
  assert(VersionCode("2.00") > VersionCode("1.99"));
  assert(VersionCode("1.9") < 0 && VersionCode("1.2x") < 0);
  assert(Matches(argv[2], r.firmware) && Matches(argv[3], r.package));
  assert(!Matches(argv[3], r.firmware));
  assert(IsManagerPackage(argv[3]));
  assert(!IsManagerPackage(argv[2]));
  Asset wrong = r.package;
  wrong.hash[0] = wrong.hash[0] == 'f' ? '0' : 'f';
  assert(!Matches(argv[3], wrong));
  wrong = r.package;
  --wrong.size;
  assert(!Matches(argv[3], wrong));
  assert(!ParseRelease(text + "x", r));
  assert(!ParseRelease(text.substr(0, text.size()-2), r));
  assert(!ParseRelease("42EDK2-1 v1/../x" + text.substr(text.find(' ', 9)), r));
  assert(!ParseRelease(std::string(513, 'x'), r));
}
