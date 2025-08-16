#include "../teambasedtests/pch.h"
#include <iostream>
#include <string>           // Needed for std::string
#include "csv_parser.h"     // Needed for parseCSV
#include "html_generator.h" // Needed for HTML generation
#include "browser_launcher.h"


int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cerr << "Usage: " << argv[0] << " <csv_file_path>" << std::endl;
        return 1;
    }
std::string csvPath = argv[1];
    auto players = parseCSV(csvPath);
    if (players.empty()) {
        std::cerr << "No valid player data found. Exiting." << std::endl;
        return EXIT_FAILURE;
    }

    for (const auto& player : players) {
        std::string htmlPath = generateHTMLPage(player, "output");
        if (!htmlPath.empty()) {
            std::cout << "Generated: " << htmlPath << std::endl;
        }
    }

    generateIndexPage(players, "output");
    launchInBrowser("output/index.html");

    return 0;
}
