#include "pch.h"
#include "CppUnitTest.h"

#include "../playerprofile/csv_parser.h"
#include "../playerprofile/html_generator.h"
#include "../playerprofile/browser_launcher.h"
#include "../playerprofile/main.cpp" // Direct include for testing main()

#include <filesystem>
#include <fstream>
#include <string>
#include <vector>
using namespace Microsoft::VisualStudio::CppUnitTestFramework;

namespace fs = std::filesystem;

namespace SportsProfilesTests
{
    TEST_CLASS(CSVParserTests)
    {
    public:

        TEST_METHOD(ParseValidCSV)
        {
            std::string csvPath = "test_valid.csv";
            std::ofstream out(csvPath);
            out << "John Doe,25,Football,50000,images/john.jpg\n";
            out.close();

            auto players = parseCSV(csvPath);
            Assert::AreEqual(size_t(1), players.size());
            Assert::AreEqual(std::string("John Doe"), players[0].name);
            Assert::AreEqual(25, players[0].age);
            Assert::AreEqual(std::string("Football"), players[0].sport);
            Assert::AreEqual(50000.0, players[0].wages);
        }

        TEST_METHOD(MissingFile)
        {
            auto players = parseCSV("nonexistent.csv");
            Assert::IsTrue(players.empty());
        }

        TEST_METHOD(MalformedRow)
        {
            std::string csvPath = "test_malformed.csv";
            std::ofstream out(csvPath);
            out << "Jane Doe,30,Basketball\n"; // Missing wages & image
            out.close();

            auto players = parseCSV(csvPath);
            Assert::IsTrue(players.empty());
        }

        TEST_METHOD(EmptyCSV)
        {
            std::string csvPath = "empty.csv";
            std::ofstream out(csvPath); // empty file
            out.close();

            auto players = parseCSV(csvPath);
            Assert::IsTrue(players.empty());
        }
    };

    TEST_CLASS(HTMLGeneratorTests)
    {
    public:

        TEST_METHOD(GenerateProfileHTML)
        {
            Player p{"John Doe", 25, "Football", 50000.0, "images/john.jpg"};
            std::string outDir = "test_output";
            fs::remove_all(outDir);

            std::string path = generateHTMLPage(p, outDir);
            Assert::IsTrue(fs::exists(path));

            std::ifstream in(path);
            std::string contents((std::istreambuf_iterator<char>(in)),
                                  std::istreambuf_iterator<char>());
            Assert::IsTrue(contents.find("John Doe") != std::string::npos);
        }

        TEST_METHOD(GenerateIndexHTML)
        {
            Player p1{"John Doe", 25, "Football", 50000.0, ""};
            Player p2{"Jane Smith", 30, "Basketball", 60000.0, ""};
            std::vector<Player> players{p1, p2};
            std::string outDir = "test_output_index";
            fs::remove_all(outDir);

            generateIndexPage(players, outDir);
            Assert::IsTrue(fs::exists(outDir + "/index.html"));
        }
    };

    TEST_CLASS(BrowserLauncherTests)
    {
    public:
        TEST_METHOD(LaunchInBrowser_DoesNotCrash)
        {
            std::ofstream("test.html") << "<html></html>";
            launchInBrowser("test.html");
            Assert::IsTrue(true); // Reached here = no crash
        }
    };

    TEST_CLASS(ControllerTests)
    {
    public:

        TEST_METHOD(Main_NoArgs_ShowsUsage)
        {
            const char* argv[] = { "program" };
            int argc = 1;
            int result = main(argc, const_cast<char**>(argv));
            Assert::AreEqual(1, result);
        }

        TEST_METHOD(Main_InvalidFile_ExitsFailure)
        {
            const char* argv[] = { "program", "nonexistent.csv" };
            int argc = 2;
            int result = main(argc, const_cast<char**>(argv));
            Assert::AreEqual(EXIT_FAILURE, result);
        }

        TEST_METHOD(Main_ValidFile_GeneratesHTML)
        {
            // Prepare CSV
            std::string csvPath = "controller_test.csv";
            std::ofstream out(csvPath);
            out << "John Doe,25,Football,50000,images/john.jpg\n";
            out << "Jane Smith,30,Basketball,60000,images/jane.jpg\n";
            out.close();

            // Prepare args
            const char* argv[] = { "program", csvPath.c_str() };
            int argc = 2;

            // Clean output dir
            fs::remove_all("output");

            int result = main(argc, const_cast<char**>(argv));
            Assert::AreEqual(0, result);

            // Verify output
            Assert::IsTrue(fs::exists("output/index.html"));
            Assert::IsTrue(fs::exists("output/John_Doe.html"));
            Assert::IsTrue(fs::exists("output/Jane_Smith.html"));
        }
    };
}
