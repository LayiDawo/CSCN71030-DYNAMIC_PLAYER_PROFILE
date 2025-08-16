#include "../teambasedtests/pch.h"
#include "browser_launcher.h"
#include <cstdlib>

void launchInBrowser(const std::string& filepath) {
#ifdef _WIN32
    std::string command = "start " + filepath;
#elif __APPLE__
    std::string command = "open " + filepath;
#else
    std::string command = "xdg-open " + filepath;
#endif
    std::system(command.c_str());
}
