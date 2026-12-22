#include "../src/app/manager.h"
#include <cassert>
#include <fstream>
#include <iterator>
#include <sys/stat.h>
using namespace core;
#ifndef BETA_INDEX
#define BETA_INDEX 0
#endif
namespace core { const char *kAppDir = "app", *kPkgDir = "pkg"; }
static bool Exists(const std::string &p) { return std::ifstream(p).good(); }
static void Touch(const std::string &p) { std::ofstream(p) << "x"; }
int main(int, char **argv)
{
  std::ifstream file(argv[1], std::ios::binary);
  std::string index((std::istreambuf_iterator<char>(file)), {});
  Release r;
  assert(ParseSignedIndex(index, r, BETA_INDEX));
  { Release b; assert(!ParseSignedIndex(index, b, !BETA_INDEX)); }   // the two channels do not mix
  assert(Matches(argv[2], r.package));
  for (size_t i : {size_t(0), size_t(64), index.size()-1}) {
    auto bad = index;
    bad[i] ^= 1;
    Release x;
    assert(!ParseSignedIndex(bad, x, BETA_INDEX));
  }
  Release x;
  assert(!ParseSignedIndex(index.substr(1), x, BETA_INDEX));

  Touch("temp");
  assert(!SavePackage("temp", r) && !Exists(PackagePath(r)));
  std::ofstream("temp", std::ios::binary) << std::ifstream(argv[2], std::ios::binary).rdbuf();
  assert(SavePackage("temp", r));
  assert(Matches(PackagePath(r).c_str(), r.package) && !Exists("temp"));

  // this build is older than the release: the saved package stays, the old update method's files go
  mkdir("app", 0777);
  for (const char *n : {"app/manager-stable.active", "app/manager-stable-ab.self", "app/manager.part", "app/log.txt",
                        "pkg/42EDKII-0.99.pkg", "pkg/42EDKII-1.00.pkg", "pkg/42EDKII-mine.pkg", "pkg/other.pkg"}) Touch(n);
  CleanOldUpdates();
  assert(Exists(PackagePath(r)));
  for (const char *n : {"app/manager-stable.active", "app/manager-stable-ab.self", "app/manager.part", "pkg/42EDKII-1.00.pkg"})
    assert(!Exists(n));
  for (const char *n : {"app/log.txt", "pkg/42EDKII-mine.pkg", "pkg/other.pkg"}) assert(Exists(n));
}
