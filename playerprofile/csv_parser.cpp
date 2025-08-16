#include "../teambasedtests/pch.h"
#include "csv_parser.h"
#include <fstream>
#include <sstream>
#include <iostream>  // for error output

std::vector<Player> parseCSV(const std::string& filepath) {
    std::ifstream file(filepath);
    std::vector<Player> players;

    if (!file.is_open()) {
        std::cerr << "Error: Could not open CSV file: " << filepath << std::endl;
        return players; // return empty vector
    }

    std::string line;
    while (std::getline(file, line)) {
        std::stringstream ss(line);
        std::string name, ageStr, sport, wagesStr, imageFilename;

        if (!std::getline(ss, name, ',')) continue;
        if (!std::getline(ss, ageStr, ',')) continue;
        if (!std::getline(ss, sport, ',')) continue;
        if (!std::getline(ss, wagesStr, ',')) continue;
        if (!std::getline(ss, imageFilename, ',')) continue;

        try {
            Player p;
            p.name = name;
            p.age = std::stoi(ageStr);
            p.sport = sport;
            p.wages = std::stod(wagesStr);
            p.imageFilename = imageFilename;

            players.push_back(p);
        }
        catch (const std::exception& e) {
            std::cerr << "Warning: Skipping bad line in CSV: " << e.what() << std::endl;
        }
    }

    return players;
}
