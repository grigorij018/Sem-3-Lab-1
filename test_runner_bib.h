#ifndef TEST_RUNNER_H
#define TEST_RUNNER_H

#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <functional>

class TestRunner {
private:
    int tests_passed;
    int tests_failed;
    std::string current_test_suite;

public:
    TestRunner() : tests_passed(0), tests_failed(0) {}

    void StartTestSuite(const std::string& suite_name) {
        current_test_suite = suite_name;
        std::cout << "=== Running Test Suite: " << suite_name << " ===" << std::endl;
    }

    template<typename T>
    void AssertEqual(const T& actual, const T& expected, const std::string& test_name) {
        if (actual == expected) {
            std::cout << "✓ PASS: " << test_name << std::endl;
            tests_passed++;
        } else {
            std::cout << "✗ FAIL: " << test_name << std::endl;
            std::cout << "  Expected: " << expected << ", Got: " << actual << std::endl;
            tests_failed++;
        }
    }

    void AssertTrue(bool condition, const std::string& test_name) {
        if (condition) {
            std::cout << "✓ PASS: " << test_name << std::endl;
            tests_passed++;
        } else {
            std::cout << "✗ FAIL: " << test_name << std::endl;
            tests_failed++;
        }
    }

    void AssertFalse(bool condition, const std::string& test_name) {
        AssertTrue(!condition, test_name);
    }

    void PrintResults() {
        std::cout << "\n=== TEST RESULTS ===" << std::endl;
        std::cout << "Total Tests: " << (tests_passed + tests_failed) << std::endl;
        std::cout << "Passed: " << tests_passed << std::endl;
        std::cout << "Failed: " << tests_failed << std::endl;
        std::cout << "Success Rate: " << (tests_passed * 100.0 / (tests_passed + tests_failed)) << "%" << std::endl;
    }

    bool AllTestsPassed() const {
        return tests_failed == 0;
    }
};

#endif