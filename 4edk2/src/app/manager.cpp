// App updates: a signed index names the release's package; the app downloads it to /data/pkg and the user installs
// it with GoldHEN's Package Installer.  Nothing here ever starts another copy of the app.
#include "manager.h"
#include "core.h"
#include "../vendor/ed25519/ed25519.h"
#include "release_key.h"
#include <dirent.h>
#include <unistd.h>
#include <sys/stat.h>
#include <stdio.h>
#include <string.h>
#include <vector>

namespace core {
#if REPEAT_UPDATE
static const char channel[] = TEST_TAG;
#else
static const char channel[] = "stable";
#endif
static const char kPkgPrefix[] = "42EDKII-";

bool ParseSignedIndex(const std::string &data, Release &r, bool beta)
{
  if (data.size() <= 64 || data.size() > 576) return false;
  auto p = reinterpret_cast<const unsigned char *>(data.data());
  if (!ed25519_verify(p, p+64, data.size()-64, kReleaseKey)) return false;
  const std::string prefix = std::string("42EDK2-APP-2/") + (beta ? "beta" : channel) + " ";
  if (data.compare(64, prefix.size(), prefix) != 0) return false;
  Release parsed;
  if (!ParseRelease("42EDK2-2 " + data.substr(64+prefix.size()), parsed)) return false;
  r = parsed;
  return true;
}

std::string PackagePath(const Release &r)
{
  return std::string(kPkgDir) + "/" + kPkgPrefix + r.version + ".pkg";
}

// The final name appears only for a complete package with the signed hash.
bool SavePackage(const char *download, const Release &r)
{
  if (!Matches(download, r.package) || !IsManagerPackage(download)) return false;
  mkdir(kPkgDir, 0777);
  chmod(download, 0666);
  return rename(download, PackagePath(r).c_str()) == 0;
}

static std::vector<std::string> List(const char *dir, const char *prefix)
{
  std::vector<std::string> out;
  DIR *d = opendir(dir);
  if (!d) return out;
  while (dirent *e = readdir(d))
    if (!strncmp(e->d_name, prefix, strlen(prefix))) out.push_back(e->d_name);
  closedir(d);
  return out;
}

// Up to 1.04 an update was a second copy of the app in data/4edk2, started by the installed one: remove what is left
// of it.  Also remove packages this app saved that are already installed.
void CleanOldUpdates()
{
  for (auto &n : List(kAppDir, "manager-stable")) unlink((std::string(kAppDir) + "/" + n).c_str());
  unlink((std::string(kAppDir) + "/manager.part").c_str());
  const size_t head = sizeof(kPkgPrefix) - 1;
  for (auto &n : List(kPkgDir, kPkgPrefix)) {
    if (n.size() <= head + 4 || n.compare(n.size() - 4, 4, ".pkg") != 0) continue;
    int v = VersionCode(n.substr(head, n.size() - head - 4));
    if (v > 0 && v <= VersionCode(APP_VERSION)) unlink((std::string(kPkgDir) + "/" + n).c_str());
  }
}
}
