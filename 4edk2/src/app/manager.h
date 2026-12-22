#pragma once
#include "update.h"

namespace core {
bool ParseSignedIndex(const std::string &data, Release &release, bool beta = false);
// where an app update is saved: GoldHEN's Package Installer lists this folder
std::string PackagePath(const Release &release);
bool SavePackage(const char *download, const Release &release);
void CleanOldUpdates();
}
