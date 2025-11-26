#ifndef TEST_CONFIG_H
#define TEST_CONFIG_H

#include <string>
#include <vector>
#include <map>
#include <variant>

struct FrequencyTestConfig {
    std::string testName;
    std::string inputData;
    int substringLength;
    int maxElements;
    std::map<std::string, int> expectedFrequencies;
};

struct StatisticsTestConfig {
    std::string testName;
    std::vector<int> inputData;
    int maxElements;
    struct ExpectedStats {
        int count;
        int sum;
        double mean;
        int min;
        int max;
        double stdDev;
        double median;
        int mode;
    } expected;
};

struct SearchTestConfig {
    std::string testName;
    std::variant<std::vector<int>, std::string> inputData;
    std::variant<int, char, std::vector<int>, std::string> searchTarget;
    std::string searchType;
    std::string dataType;
    bool caseSensitive;
    int maxElements;
    std::vector<int> expectedPositions;
    int expectedOccurrences;
};

struct TestSuite {
    std::vector<FrequencyTestConfig> frequencyTests;
    std::vector<StatisticsTestConfig> statisticsTests;
    std::vector<SearchTestConfig> searchTests;
};

#endif