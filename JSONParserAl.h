#ifndef JSON_PARSER_H
#define JSON_PARSER_H

#include "TestConfigAl.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <algorithm>

class JSONParser {
private:
    std::string trim(const std::string& str) {
        size_t start = str.find_first_not_of(" \t\n\r");
        size_t end = str.find_last_not_of(" \t\n\r");
        if (start == std::string::npos) return "";
        return str.substr(start, end - start + 1);
    }

    std::string unquote(const std::string& str) {
        if (str.length() >= 2 && str[0] == '"' && str[str.length()-1] == '"') {
            return str.substr(1, str.length()-2);
        }
        return str;
    }

    std::vector<std::string> splitArray(const std::string& arrayStr) {
        std::vector<std::string> result;
        std::string content = arrayStr.substr(1, arrayStr.length()-2);
        std::stringstream ss(content);
        std::string item;
        
        while (std::getline(ss, item, ',')) {
            result.push_back(trim(unquote(item)));
        }
        
        return result;
    }

public:
    TestSuite parseFromFile(const std::string& filename) {
        TestSuite suite;
        std::ifstream file(filename);
        
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open test file: " + filename);
        }

        std::string line;
        std::string currentSection;
        
        while (std::getline(file, line)) {
            line = trim(line);
            
            if (line.empty() || line[0] == '#') continue;
            
            if (line[0] == '[' && line[line.length()-1] == ']') {
                currentSection = line.substr(1, line.length()-2);
                continue;
            }
            
            size_t colonPos = line.find(':');
            if (colonPos == std::string::npos) continue;
            
            std::string key = trim(line.substr(0, colonPos));
            std::string value = trim(line.substr(colonPos + 1));
            
            if (currentSection == "FrequencyTests") {
                parseFrequencyTest(key, value, suite.frequencyTests);
            } else if (currentSection == "StatisticsTests") {
                parseStatisticsTest(key, value, suite.statisticsTests);
            } else if (currentSection == "SearchTests") {
                parseSearchTest(key, value, suite.searchTests);
            }
        }
        
        return suite;
    }

private:
    void parseFrequencyTest(const std::string& key, const std::string& value, 
                           std::vector<FrequencyTestConfig>& tests) {
        static FrequencyTestConfig currentTest;
        
        if (key == "TestName") {
            if (!currentTest.testName.empty()) {
                tests.push_back(currentTest);
            }
            currentTest = FrequencyTestConfig();
            currentTest.testName = unquote(value);
        } else if (key == "InputData") {
            currentTest.inputData = unquote(value);
        } else if (key == "SubstringLength") {
            currentTest.substringLength = std::stoi(value);
        } else if (key == "MaxElements") {
            currentTest.maxElements = std::stoi(value);
        } else if (key == "ExpectedFrequency") {
            size_t equalPos = value.find('=');
            if (equalPos != std::string::npos) {
                std::string substring = unquote(trim(value.substr(0, equalPos)));
                int frequency = std::stoi(trim(value.substr(equalPos + 1)));
                currentTest.expectedFrequencies[substring] = frequency;
            }
        } else if (key == "EndTest") {
            tests.push_back(currentTest);
            currentTest = FrequencyTestConfig();
        }
    }

    void parseStatisticsTest(const std::string& key, const std::string& value,
                            std::vector<StatisticsTestConfig>& tests) {
        static StatisticsTestConfig currentTest;
        
        if (key == "TestName") {
            if (!currentTest.testName.empty()) {
                tests.push_back(currentTest);
            }
            currentTest = StatisticsTestConfig();
            currentTest.testName = unquote(value);
        } else if (key == "InputData") {
            auto items = splitArray(value);
            for (const auto& item : items) {
                currentTest.inputData.push_back(std::stoi(item));
            }
        } else if (key == "MaxElements") {
            currentTest.maxElements = std::stoi(value);
        } else if (key == "ExpectedCount") {
            currentTest.expected.count = std::stoi(value);
        } else if (key == "ExpectedSum") {
            currentTest.expected.sum = std::stoi(value);
        } else if (key == "ExpectedMean") {
            currentTest.expected.mean = std::stod(value);
        } else if (key == "ExpectedMin") {
            currentTest.expected.min = std::stoi(value);
        } else if (key == "ExpectedMax") {
            currentTest.expected.max = std::stoi(value);
        } else if (key == "ExpectedStdDev") {
            currentTest.expected.stdDev = std::stod(value);
        } else if (key == "ExpectedMedian") {
            currentTest.expected.median = std::stod(value);
        } else if (key == "ExpectedMode") {
            currentTest.expected.mode = std::stoi(value);
        } else if (key == "EndTest") {
            tests.push_back(currentTest);
            currentTest = StatisticsTestConfig();
        }
    }

    void parseSearchTest(const std::string& key, const std::string& value,
                        std::vector<SearchTestConfig>& tests) {
        static SearchTestConfig currentTest;
        
        if (key == "TestName") {
            if (!currentTest.testName.empty()) {
                tests.push_back(currentTest);
            }
            currentTest = SearchTestConfig();
            currentTest.testName = unquote(value);
        } else if (key == "DataType") {
            currentTest.dataType = unquote(value);
        } else if (key == "SearchType") {
            currentTest.searchType = unquote(value);
        } else if (key == "InputData") {
            if (currentTest.dataType == "int") {
                auto items = splitArray(value);
                std::vector<int> numbers;
                for (const auto& item : items) {
                    numbers.push_back(std::stoi(item));
                }
                currentTest.inputData = numbers;
            } else {
                currentTest.inputData = unquote(value);
            }
        } else if (key == "SearchTarget") {
            if (currentTest.searchType == "value") {
                if (currentTest.dataType == "int") {
                    currentTest.searchTarget = std::stoi(value);
                } else {
                    currentTest.searchTarget = unquote(value)[0];
                }
            } else {
                if (currentTest.dataType == "int") {
                    auto items = splitArray(value);
                    std::vector<int> numbers;
                    for (const auto& item : items) {
                        numbers.push_back(std::stoi(item));
                    }
                    currentTest.searchTarget = numbers;
                } else {
                    currentTest.searchTarget = unquote(value);
                }
            }
        } else if (key == "CaseSensitive") {
            currentTest.caseSensitive = (value == "true");
        } else if (key == "MaxElements") {
            currentTest.maxElements = std::stoi(value);
        } else if (key == "ExpectedPositions") {
            auto items = splitArray(value);
            for (const auto& item : items) {
                currentTest.expectedPositions.push_back(std::stoi(item));
            }
        } else if (key == "ExpectedOccurrences") {
            currentTest.expectedOccurrences = std::stoi(value);
        } else if (key == "EndTest") {
            tests.push_back(currentTest);
            currentTest = SearchTestConfig();
        }
    }
};

#endif