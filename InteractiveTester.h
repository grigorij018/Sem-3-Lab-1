#ifndef INTERACTIVE_TESTER_H
#define INTERACTIVE_TESTER_H

#include "TestConfigAl.h"
#include "JSONParserAl.h"
#include "TestUtils.h"
#include "StringFrequencyAnalyzer.h"
#include "StreamStatistics.h"
#include "SequenceSearch.h"
#include <iostream>
#include <iomanip>
#include <cmath>

class InteractiveTester
{
private:
    int passedTests;
    int totalTests;

public:
    InteractiveTester() : passedTests(0), totalTests(0) {}

    void RunFromConfig(const std::string &configFile)
    {
        std::cout << "=== ЗАПУСК ТЕСТОВ ИЗ КОНФИГУРАЦИОННОГО ФАЙЛА ===\n"
                  << std::endl;

        try
        {
            JSONParser parser;
            TestSuite suite = parser.parseFromFile(configFile);

            RunFrequencyTests(suite.frequencyTests);
            RunStatisticsTests(suite.statisticsTests);
            RunSearchTests(suite.searchTests);

            PrintResults();
        }
        catch (const std::exception &e)
        {
            std::cout << "❌ Ошибка загрузки тестов: " << e.what() << std::endl;
        }
    }

    void RunManualTests()
    {
        std::cout << "=== ИНТЕРАКТИВНОЕ ТЕСТИРОВАНИЕ ===\n"
                  << std::endl;

        int choice;
        do
        {
            std::cout << "Выберите тип тестирования:\n";
            std::cout << "1. Анализ частоты подстрок\n";
            std::cout << "2. Статистика потока\n";
            std::cout << "3. Поиск в последовательностях\n";
            std::cout << "0. Выход\n";
            std::cout << "Ваш выбор: ";
            std::cin >> choice;
            std::cin.ignore();

            switch (choice)
            {
            case 1:
                ManualFrequencyTest();
                break;
            case 2:
                ManualStatisticsTest();
                break;
            case 3:
                ManualSearchTest();
                break;
            case 0:
                std::cout << "Завершение работы.\n";
                break;
            default:
                std::cout << "Неверный выбор!\n";
            }
        } while (choice != 0);
    }

private:
    void RunFrequencyTests(const std::vector<FrequencyTestConfig> &tests)
    {
        std::cout << "=== ТЕСТЫ АНАЛИЗА ЧАСТОТЫ ПОДСТРОК ===\n"
                  << std::endl;

        for (const auto &test : tests)
        {
            std::cout << "🧪 Тест: " << test.testName << std::endl;

            try
            {
                StringFrequencyAnalyzer analyzer(test.substringLength);
                LazySequence<char> *seq = TestUtils::CreateLazySequenceFromString(test.inputData);

                analyzer.AnalyzeFromLazySequence(seq, test.maxElements);
                delete seq;

                bool testPassed = true;
                for (const auto &expected : test.expectedFrequencies)
                {
                    int actualFrequency = analyzer.GetFrequency(expected.first);
                    if (!CheckResult(expected.first, actualFrequency, expected.second))
                    {
                        testPassed = false;
                    }
                }

                if (testPassed)
                {
                    std::cout << "✅ ТЕСТ ПРОЙДЕН\n"
                              << std::endl;
                    passedTests++;
                }
                else
                {
                    std::cout << "❌ ТЕСТ ПРОВАЛЕН\n"
                              << std::endl;
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "❌ Ошибка выполнения: " << e.what() << "\n"
                          << std::endl;
            }

            totalTests++;
        }
    }

    void RunStatisticsTests(const std::vector<StatisticsTestConfig> &tests)
    {
        std::cout << "=== ТЕСТЫ СТАТИСТИКИ ПОТОКА ===\n"
                  << std::endl;

        for (const auto &test : tests)
        {
            std::cout << "🧪 Тест: " << test.testName << std::endl;

            try
            {
                StreamStatistics<int> stats;
                LazySequence<int> *seq = TestUtils::CreateLazySequenceFromVector(test.inputData);

                stats.AnalyzeFromLazySequence(seq, test.maxElements);
                delete seq;

                bool testPassed = true;
                testPassed &= CheckResult("Count", stats.GetCount(), test.expected.count);
                testPassed &= CheckResult("Sum", stats.GetSum(), test.expected.sum);
                testPassed &= CheckResult("Mean", stats.GetMean(), test.expected.mean, 0.01);
                testPassed &= CheckResult("Min", stats.GetMin(), test.expected.min);
                testPassed &= CheckResult("Max", stats.GetMax(), test.expected.max);
                testPassed &= CheckResult("StdDev", stats.GetStandardDeviation(), test.expected.stdDev, 0.01);
                testPassed &= CheckResult("Median", stats.GetMedian(), test.expected.median, 0.01);
                testPassed &= CheckResult("Mode", stats.GetMode(), test.expected.mode);

                if (testPassed)
                {
                    std::cout << "✅ ТЕСТ ПРОЙДЕН\n"
                              << std::endl;
                    passedTests++;
                }
                else
                {
                    std::cout << "❌ ТЕСТ ПРОВАЛЕН\n"
                              << std::endl;
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "❌ Ошибка выполнения: " << e.what() << "\n"
                          << std::endl;
            }

            totalTests++;
        }
    }

    void RunSearchTests(const std::vector<SearchTestConfig> &tests)
    {
        std::cout << "=== ТЕСТЫ ПОИСКА В ПОСЛЕДОВАТЕЛЬНОСТЯХ ===\n"
                  << std::endl;

        for (const auto &test : tests)
        {
            std::cout << "🧪 Тест: " << test.testName << std::endl;

            try
            {
                if (test.dataType == "int")
                {
                    SequenceSearch<int> search;
                    const auto &inputData = std::get<std::vector<int>>(test.inputData);
                    LazySequence<int> *seq = TestUtils::CreateLazySequenceFromVector(inputData);

                    if (test.searchType == "value")
                    {
                        int target = std::get<int>(test.searchTarget);
                        search.SearchInLazySequence(seq, target, test.maxElements);
                    }
                    else
                    {
                        const auto &target = std::get<std::vector<int>>(test.searchTarget);
                        search.SearchSubsequence(seq, target, test.maxElements);
                    }

                    delete seq;

                    bool testPassed = CheckResult("Occurrences", search.GetOccurrences(), test.expectedOccurrences);
                    testPassed &= CheckResult("Positions", search.GetPositions(), test.expectedPositions);

                    if (testPassed)
                    {
                        std::cout << "✅ ТЕСТ ПРОЙДЕН\n"
                                  << std::endl;
                        passedTests++;
                    }
                    else
                    {
                        std::cout << "❌ ТЕСТ ПРОВАЛЕН\n"
                                  << std::endl;
                    }
                }
                else
                {
                    SequenceSearch<char> search;
                    search.SetCaseSensitive(test.caseSensitive);
                    std::string inputStr = std::get<std::string>(test.inputData);
                    LazySequence<char> *seq = TestUtils::CreateLazySequenceFromString(inputStr);

                    if (test.searchType == "value")
                    {
                        char target = std::get<char>(test.searchTarget);
                        search.SearchInLazySequence(seq, target, test.maxElements);
                    }
                    else
                    {
                        std::string targetStr = std::get<std::string>(test.searchTarget);
                        std::vector<char> target(targetStr.begin(), targetStr.end());
                        search.SearchSubsequence(seq, target, test.maxElements);
                    }

                    delete seq;

                    bool testPassed = CheckResult("Occurrences", search.GetOccurrences(), test.expectedOccurrences);
                    testPassed &= CheckResult("Positions", search.GetPositions(), test.expectedPositions);

                    if (testPassed)
                    {
                        std::cout << "✅ ТЕСТ ПРОЙДЕН\n"
                                  << std::endl;
                        passedTests++;
                    }
                    else
                    {
                        std::cout << "❌ ТЕСТ ПРОВАЛЕН\n"
                                  << std::endl;
                    }
                }
            }
            catch (const std::exception &e)
            {
                std::cout << "❌ Ошибка выполнения: " << e.what() << "\n"
                          << std::endl;
            }

            totalTests++;
        }
    }

    template <typename T>
    bool CheckResult(const std::string &param, T actual, T expected, double tolerance = 0)
    {
        bool passed;
        if constexpr (std::is_floating_point_v<T>)
        {
            passed = std::abs(actual - expected) <= tolerance;
        }
        else
        {
            passed = (actual == expected);
        }

        if (passed)
        {
            std::cout << "  ✓ " << param << ": " << actual << std::endl;
        }
        else
        {
            std::cout << "  ✗ " << param << ": ожидалось " << expected << ", получено " << actual << std::endl;
        }

        return passed;
    }

    bool CheckResult(const std::string &param, const std::vector<int> &actual, const std::vector<int> &expected)
    {
        bool passed = (actual == expected);

        if (passed)
        {
            std::cout << "  ✓ " << param << ": [";
            for (size_t i = 0; i < actual.size(); ++i)
            {
                if (i > 0)
                    std::cout << ", ";
                std::cout << actual[i];
            }
            std::cout << "]" << std::endl;
        }
        else
        {
            std::cout << "  ✗ " << param << ": ожидалось [";
            for (size_t i = 0; i < expected.size(); ++i)
            {
                if (i > 0)
                    std::cout << ", ";
                std::cout << expected[i];
            }
            std::cout << "], получено [";
            for (size_t i = 0; i < actual.size(); ++i)
            {
                if (i > 0)
                    std::cout << ", ";
                std::cout << actual[i];
            }
            std::cout << "]" << std::endl;
        }

        return passed;
    }

    void PrintResults()
    {
        std::cout << "=== РЕЗУЛЬТАТЫ ТЕСТИРОВАНИЯ ===" << std::endl;
        std::cout << "Всего тестов: " << totalTests << std::endl;
        std::cout << "Пройдено: " << passedTests << std::endl;
        std::cout << "Провалено: " << (totalTests - passedTests) << std::endl;
        std::cout << "Успешность: " << std::fixed << std::setprecision(1)
                  << (totalTests > 0 ? (100.0 * passedTests / totalTests) : 0) << "%" << std::endl;
    }

    void ManualFrequencyTest()
    {
        std::cout << "\n=== РУЧНОЙ ТЕСТ ЧАСТОТЫ ПОДСТРОК ===\n"
                  << std::endl;

        std::string text;
        int substringLength, maxElements;

        std::cout << "Введите текст для анализа: ";
        std::getline(std::cin, text);

        std::cout << "Введите длину подстроки: ";
        std::cin >> substringLength;

        std::cout << "Введите максимальное количество элементов: ";
        std::cin >> maxElements;
        std::cin.ignore();

        try
        {
            StringFrequencyAnalyzer analyzer(substringLength);
            LazySequence<char> *seq = TestUtils::CreateLazySequenceFromString(text);

            analyzer.AnalyzeFromLazySequence(seq, maxElements);
            delete seq;

            auto topResults = analyzer.GetTopFrequencies(10);

            std::cout << "\nТоп-10 самых частых подстрок:\n";
            for (const auto &result : topResults)
            {
                std::cout << "  '" << result.first << "': " << result.second << " раз\n";
            }
        }
        catch (const std::exception &e)
        {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }

    void ManualStatisticsTest()
    {
        std::cout << "\n=== РУЧНОЙ ТЕСТ СТАТИСТИКИ ===\n"
                  << std::endl;

        std::string input;
        int maxElements;

        std::cout << "Введите числа через пробел: ";
        std::getline(std::cin, input);

        std::cout << "Введите максимальное количество элементов: ";
        std::cin >> maxElements;
        std::cin.ignore();

        try
        {
            std::vector<int> numbers;
            std::stringstream ss(input);
            int num;
            while (ss >> num)
            {
                numbers.push_back(num);
            }

            StreamStatistics<int> stats;
            LazySequence<int> *seq = TestUtils::CreateLazySequenceFromVector(numbers);

            stats.AnalyzeFromLazySequence(seq, maxElements);
            delete seq;

            std::cout << "\nРезультаты статистики:\n";
            std::cout << "  Количество: " << stats.GetCount() << std::endl;
            std::cout << "  Сумма: " << stats.GetSum() << std::endl;
            std::cout << "  Среднее: " << stats.GetMean() << std::endl;
            std::cout << "  Мин/Макс: " << stats.GetMin() << "/" << stats.GetMax() << std::endl;
            std::cout << "  Стандартное отклонение: " << stats.GetStandardDeviation() << std::endl;
            std::cout << "  Медиана: " << stats.GetMedian() << std::endl;
            std::cout << "  Мода: " << stats.GetMode() << std::endl;
        }
        catch (const std::exception &e)
        {
            std::cout << "Ошибка: " << e.what() << std::endl;
        }
    }

    void ManualSearchTest()
    {
        std::cout << "\n=== РУЧНОЙ ТЕСТ ПОИСКА ===\n"
                  << std::endl;

        int dataType, searchType;
        std::string inputData, searchTarget;
        int maxElements;
        bool caseSensitive = true;

        std::cout << "Выберите тип данных:\n";
        std::cout << "1. Целые числа\n";
        std::cout << "2. Символы/текст\n";
        std::cout << "Ваш выбор: ";
        std::cin >> dataType;
        std::cin.ignore();

        std::cout << "Выберите тип поиска:\n";
        std::cout << "1. Поиск значения\n";
        std::cout << "2. Поиск подпоследовательности\n";
        std::cout << "Ваш выбор: ";
        std::cin >> searchType;
        std::cin.ignore();

        if (dataType == 1)
        {
            std::cout << "Введите числа через пробел: ";
        }
        else
        {
            std::cout << "Введите текст: ";
        }
        std::getline(std::cin, inputData);

        if (searchType == 1)
        {
            if (dataType == 1)
            {
                std::cout << "Введите число для поиска: ";
            }
            else
            {
                std::cout << "Введите символ для поиска: ";
            }
        }
        else
        {
            if (dataType == 1)
            {
                std::cout << "Введите подпоследовательность чисел через пробел: ";
            }
            else
            {
                std::cout << "Введите подстроку для поиска: ";
            }
        }
        std::getline(std::cin, searchTarget);

        if (dataType == 2)
        {
            std::string caseChoice;
            std::cout << "Учитывать регистр? (y/n): ";
            std::getline(std::cin, caseChoice);
            caseSensitive = (caseChoice == "y" || caseChoice == "Y");
        }

        std::cout << "Введите максимальное количество элементов: ";
        std::cin >> maxElements;
        std::cin.ignore();

        try
        {
            if (dataType == 1)
            {
                std::vector<int> numbers;
                std::stringstream ss(inputData);
                int num;
                while (ss >> num)
                {
                    numbers.push_back(num);
                }

                LazySequence<int> *seq = TestUtils::CreateLazySequenceFromVector(numbers);
                SequenceSearch<int> search;

                if (searchType == 1)
                {
                    int target = std::stoi(searchTarget);
                    search.SearchInLazySequence(seq, target, maxElements);

                    std::cout << "\n🔍 РЕЗУЛЬТАТЫ ПОИСКА:\n";
                    std::cout << "Искомое значение: " << target << std::endl;
                    std::cout << "Найдено вхождений: " << search.GetOccurrences() << std::endl;

                    const auto &positions = search.GetPositions();
                    if (!positions.empty())
                    {
                        std::cout << "Позиции: ";
                        for (size_t i = 0; i < positions.size(); ++i)
                        {
                            if (i > 0)
                                std::cout << ", ";
                            std::cout << positions[i];
                        }
                        std::cout << std::endl;

                        std::cout << "Контекст:\n";
                        for (int pos : positions)
                        {
                            int start = std::max(0, pos - 2);
                            int end = std::min(numbers.size() - 1, (size_t)(pos + 2));
                            std::cout << "  Позиция " << pos << ": ...";
                            for (int i = start; i <= end; ++i)
                            {
                                if (i == pos)
                                {
                                    std::cout << " [" << numbers[i] << "] ";
                                }
                                else
                                {
                                    std::cout << " " << numbers[i] << " ";
                                }
                            }
                            std::cout << "...\n";
                        }
                    }
                    else
                    {
                        std::cout << "Значение не найдено.\n";
                    }
                }
                else
                {
                    std::vector<int> subsequence;
                    std::stringstream ss_target(searchTarget);
                    int num_target;
                    while (ss_target >> num_target)
                    {
                        subsequence.push_back(num_target);
                    }

                    search.SearchSubsequence(seq, subsequence, maxElements);

                    std::cout << "\n🔍 РЕЗУЛЬТАТЫ ПОИСКА ПОДПОСЛЕДОВАТЕЛЬНОСТИ:\n";
                    std::cout << "Искомая подпоследовательность: [";
                    for (size_t i = 0; i < subsequence.size(); ++i)
                    {
                        if (i > 0)
                            std::cout << ", ";
                        std::cout << subsequence[i];
                    }
                    std::cout << "]" << std::endl;
                    std::cout << "Найдено вхождений: " << search.GetOccurrences() << std::endl;

                    const auto &positions = search.GetPositions();
                    if (!positions.empty())
                    {
                        std::cout << "Начальные позиции: ";
                        for (size_t i = 0; i < positions.size(); ++i)
                        {
                            if (i > 0)
                                std::cout << ", ";
                            std::cout << positions[i];
                        }
                        std::cout << std::endl;

                        std::cout << "Контекст:\n";
                        for (int pos : positions)
                        {
                            std::cout << "  Позиция " << pos << ": ";
                            for (size_t i = 0; i < subsequence.size(); ++i)
                            {
                                if (i > 0)
                                    std::cout << " ";
                                std::cout << numbers[pos + i];
                            }
                            std::cout << std::endl;
                        }
                    }
                    else
                    {
                        std::cout << "Подпоследовательность не найдена.\n";
                    }
                }

                delete seq;
            }
            else
            {
                LazySequence<char> *seq = TestUtils::CreateLazySequenceFromString(inputData);
                SequenceSearch<char> search;
                search.SetCaseSensitive(caseSensitive);

                if (searchType == 1)
                {
                    char target = searchTarget[0];
                    search.SearchInLazySequence(seq, target, maxElements);

                    std::cout << "\n🔍 РЕЗУЛЬТАТЫ ПОИСКА:\n";
                    std::cout << "Искомый символ: '" << target << "'" << std::endl;
                    std::cout << "Чувствительность к регистру: " << (caseSensitive ? "да" : "нет") << std::endl;
                    std::cout << "Найдено вхождений: " << search.GetOccurrences() << std::endl;

                    const auto &positions = search.GetPositions();
                    if (!positions.empty())
                    {
                        std::cout << "Позиции: ";
                        for (size_t i = 0; i < positions.size(); ++i)
                        {
                            if (i > 0)
                                std::cout << ", ";
                            std::cout << positions[i];
                        }
                        std::cout << std::endl;

                        std::cout << "Контекст:\n";
                        for (int pos : positions)
                        {
                            int start = std::max(0, pos - 5);
                            int end = std::min(inputData.length() - 1, (size_t)(pos + 5));
                            std::cout << "  Позиция " << pos << ": ...";
                            for (int i = start; i <= end; ++i)
                            {
                                if (i == pos)
                                {
                                    std::cout << "[" << inputData[i] << "]";
                                }
                                else
                                {
                                    std::cout << inputData[i];
                                }
                            }
                            std::cout << "...\n";
                        }
                    }
                    else
                    {
                        std::cout << "Символ не найден.\n";
                    }
                }
                else
                {
                    std::vector<char> subsequence(searchTarget.begin(), searchTarget.end());
                    search.SearchSubsequence(seq, subsequence, maxElements);

                    std::cout << "\n🔍 РЕЗУЛЬТАТЫ ПОИСКА ПОДСТРОКИ:\n";
                    std::cout << "Искомая подстрока: \"" << searchTarget << "\"" << std::endl;
                    std::cout << "Чувствительность к регистру: " << (caseSensitive ? "да" : "нет") << std::endl;
                    std::cout << "Найдено вхождений: " << search.GetOccurrences() << std::endl;

                    const auto &positions = search.GetPositions();
                    if (!positions.empty())
                    {
                        std::cout << "Начальные позиции: ";
                        for (size_t i = 0; i < positions.size(); ++i)
                        {
                            if (i > 0)
                                std::cout << ", ";
                            std::cout << positions[i];
                        }
                        std::cout << std::endl;

                        std::cout << "Контекст:\n";
                        for (int pos : positions)
                        {
                            int start = std::max(0, pos - 3);
                            int end = std::min(inputData.length() - 1, (size_t)(pos + searchTarget.length() + 2));
                            std::cout << "  Позиция " << pos << ": ...";
                            for (int i = start; i <= end; ++i)
                            {
                                if (i == pos)
                                {
                                    std::cout << "[";
                                }
                                std::cout << inputData[i];
                                if (i == pos + searchTarget.length() - 1)
                                {
                                    std::cout << "]";
                                }
                            }
                            std::cout << "...\n";
                        }
                    }
                    else
                    {
                        std::cout << "Подстрока не найдена.\n";
                    }
                }

                delete seq;
            }
        }
        catch (const std::exception &e)
        {
            std::cout << "❌ Ошибка: " << e.what() << std::endl;
        }

        std::cout << "\nНажмите Enter для продолжения...";
        std::cin.ignore();
    }
};

#endif