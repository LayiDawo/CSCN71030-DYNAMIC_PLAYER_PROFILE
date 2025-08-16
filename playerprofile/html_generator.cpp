#include "../teambasedtests/pch.h"
#include "html_generator.h"
#include <fstream>
#include <sstream>
#include <filesystem>
#include <iomanip> // for fixed and setprecision
namespace fs = std::filesystem;

// Helper to safely format numbers
std::string formatCurrency(double value) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << value;
    return oss.str();
}

// Profile page HTML
std::string formatPlayerToHTML(const Player& p) {
    std::ostringstream html;
    std::string imageToShow = p.imageFilename.empty()
        ? "https://via.placeholder.com/300x200?text=No+Image"
        : p.imageFilename;

    html << "<!DOCTYPE html>\n<html>\n<head>\n"
        << "<meta charset='UTF-8'>\n"
        << "<title>" << p.name << "'s Profile</title>\n"
        << "<link rel='stylesheet' href='style.css'>\n"
        << "</head>\n<body>\n"
        << "<div class='container'>\n"
        << "<div class='card'>\n";

    html << "<img src='" << imageToShow << "' alt='Player image'>\n";
    html << "<h2>" << p.name << "</h2>\n"
        << "<ul>\n"
        << "<li><strong>Age:</strong> " << p.age << "</li>\n"
        << "<li><strong>Sport:</strong> " << p.sport << "</li>\n"
        << "<li><strong>Wages:</strong> $" << formatCurrency(p.wages) << "</li>\n"
        << "</ul>\n"
        << "<a href='index.html'>&larr; Back to Index</a>\n"
        << "</div>\n</div>\n"
        << "</body>\n</html>";

    return html.str();
}

std::string generateHTMLPage(const Player& p, const std::string& outputDir) {
    fs::create_directories(outputDir);
    std::string safeName = p.name;
    for (auto& c : safeName) { if (c == ' ') c = '_'; } // spaces → underscores
    std::string filename = outputDir + "/" + safeName + "_profile.html";
    std::ofstream file(filename);

    if (file.is_open()) {
        file << formatPlayerToHTML(p);
        file.close();
        return filename;
    }
    return "";
}

// Index page HTML
void generateIndexPage(const std::vector<Player>& players, const std::string& outputDir) {
    fs::create_directories(outputDir);
    std::ofstream file(outputDir + "/index.html");

    if (file.is_open()) {
        file << "<!DOCTYPE html>\n<html>\n<head>\n"
            << "<meta charset='UTF-8'>\n"
            << "<title>Player Profiles</title>\n"
            << "<link rel='stylesheet' href='style.css'>\n"
            << "</head>\n<body>\n"
            << "<div class='container'>\n"
            << "<h1>Player Profiles</h1>\n"
            << "<div class='grid'>\n";

        for (const auto& p : players) {
            std::string safeName = p.name;
            for (auto& c : safeName) { if (c == ' ') c = '_'; }

            std::string imageToShow = p.imageFilename.empty()
                ? "https://via.placeholder.com/300x200?text=No+Image"
                : p.imageFilename;

            file << "<div class='card'>\n";
            file << "<img src='" << imageToShow << "' alt='" << p.name << "'>\n";
            file << "<h2>" << p.name << "</h2>\n";
            file << "<p>Sport: " << p.sport << "</p>\n";
            file << "<p>Wages: $" << formatCurrency(p.wages) << "</p>\n";
            file << "<a href='" << safeName << "_profile.html'>View Profile</a>\n";
            file << "</div>\n";
        }

        file << "</div>\n</div>\n</body>\n</html>";
        file.close();
    }
}
