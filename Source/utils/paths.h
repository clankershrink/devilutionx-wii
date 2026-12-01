#pragma once

#include <string>

namespace devilution {

namespace paths {

const std::string &BasePath();
const std::string &PrefPath();
const std::string &ConfigPath();
const std::string &AssetsPath();

void SetBasePath(const std::string &path);
void SetPrefPath(const std::string &path);
void SetConfigPath(const std::string &path);
void SetAssetsPath(const std::string &path);

// On Wii, SDL_GetBasePath() uses getcwd(), which libfat sets from argv[0]
// when Homebrew Channel launches the DOL (sd:/ or usb:/...). Dolphin -e
// passes no argv; fall back to the CLANKERSHRINK Homebrew app folder.
#if defined(__wii__) || defined(__WII__)
void InitWiiPathsFromArgv(int argc, char **argv);
#endif

} // namespace paths

} // namespace devilution
