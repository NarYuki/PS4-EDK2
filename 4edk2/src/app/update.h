#pragma once
#include <functional>
#include <string>

namespace core {
struct Asset {
  long long size = 0;
  std::string hash;
};
struct Release {
  std::string tag, version, name;
  Asset firmware, package;
  bool offerFirmware = false;
  std::string currentFirmware;
  std::string changelog;         // of the newest release found; empty: could not be read
  std::string betaVersion;       // a beta newer than this app and the stable release, whether or not it is offered
};
int VersionCode(const std::string &s);           // "1.05", betas "1.05b", "1.05b2"; -1: not a version
std::string BaseVersion(const std::string &s);   // without the beta suffix
bool ParseRelease(const std::string &text, Release &out);
bool Matches(const char *path, const Asset &expected);
bool PreserveFirmware(const Asset &next);
bool StartCheck(bool beta); // beta: offer the newest beta when it is newer than the stable release
bool PollCheck(Release &out, bool &ok);
bool IsManagerPackage(const char *path);
extern const char kManagerId[];
enum class UpdateResult { Saved, Installed, Cancelled, Failed };
bool StartUpdate(const Release &release, bool app);
int UpdatePercent(); // 0..100 downloading, 101 verifying, 102 installing
bool CancelUpdate();
bool PollUpdate(UpdateResult &result, std::string &error);
}
