#pragma once

#include "../teambasedtests/pch.h"
#include <string>
#include <vector>
#include "player.h"

std::string formatPlayerToHTML(const Player& p);
std::string generateHTMLPage(const Player& p, const std::string& outputDir);
void generateIndexPage(const std::vector<Player>& players, const std::string& outputDir);

