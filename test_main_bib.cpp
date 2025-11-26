#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <functional>
#include "Cardinal.h"
#include "LazySequence.h"
#include "ArraySequence.h"
#include "test_runner_bib.h"
#include "json_test_parser.h"


int FibonacciRule(Sequence<int>* context) {
    int n = context->GetLength();
    if (n == 0) return 0;
    if (n == 1) return 1;
    int a = context->Get(n - 2);
    int b = context->Get(n - 1);
    return a + b;
}

int SquareRule(Sequence<int>* context) {
    int n = context->GetLength();
    return n * n;
}

int ConstantRule(Sequence<int>* context) {
    return 42;
}

class CardinalTester {
private:
    TestRunner& runner;

public:
    CardinalTester(TestRunner& test_runner) : runner(test_runner) {}

    void RunTests(const JSONValue& test_cases) {
        runner.StartTestSuite("Cardinal Tests");

        for (size_t i = 0; i < test_cases.Size(); i++) {
            const JSONValue& test_case = test_cases[i];
            std::string test_name = test_case["name"].AsString();
            
            if (test_name == "finite_cardinal_operations") {
                TestFiniteOperations(test_case);
            } else if (test_name == "infinite_cardinal_operations") {
                TestInfiniteOperations(test_case);
            }
        }
    }

private:
    void TestFiniteOperations(const JSONValue& test_case) {
        std::vector<int> values;
        for (size_t i = 0; i < test_case["values"].Size(); i++) {
            values.push_back(test_case["values"][i].AsInt());
        }

        std::vector<Cardinal> cardinals;
        for (int value : values) {
            cardinals.push_back(Cardinal(static_cast<size_t>(value)));
        }

        const JSONValue& expected_results = test_case["expected_results"];
        size_t result_index = 0;

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "0 + 5") {
            Cardinal result = cardinals[0] + cardinals[1];
            runner.AssertEqual(result.GetFiniteValue(), 
                             static_cast<size_t>(expected_results[result_index]["result"].AsInt()),
                             "Finite Cardinal Addition 0 + 5");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "5 + 10") {
            Cardinal result = cardinals[1] + cardinals[2];
            runner.AssertEqual(result.GetFiniteValue(), 
                             static_cast<size_t>(expected_results[result_index]["result"].AsInt()),
                             "Finite Cardinal Addition 5 + 10");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "0 == 0") {
            bool result = cardinals[0] == cardinals[0];
            runner.AssertEqual(result, expected_results[result_index]["result"].AsBool(),
                             "Finite Cardinal Equality 0 == 0");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "5 == 5") {
            bool result = cardinals[1] == cardinals[1];
            runner.AssertEqual(result, expected_results[result_index]["result"].AsBool(),
                             "Finite Cardinal Equality 5 == 5");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "5 == 10") {
            bool result = cardinals[1] == cardinals[2];
            runner.AssertEqual(result, expected_results[result_index]["result"].AsBool(),
                             "Finite Cardinal Equality 5 == 10");
            result_index++;
        }
    }

    void TestInfiniteOperations(const JSONValue& test_case) {
        Cardinal infinite = Cardinal::Infinite();
        Cardinal finite = Cardinal(static_cast<size_t>(5));

        const JSONValue& expected_results = test_case["expected_results"];
        size_t result_index = 0;

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "inf + 5") {
            Cardinal result = infinite + finite;
            runner.AssertTrue(result.IsInfinite(), "Infinite + Finite = Infinite");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "inf + inf") {
            Cardinal result = infinite + infinite;
            runner.AssertTrue(result.IsInfinite(), "Infinite + Infinite = Infinite");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "inf == inf") {
            bool result = infinite == infinite;
            runner.AssertEqual(result, expected_results[result_index]["result"].AsBool(),
                             "Infinite == Infinite");
            result_index++;
        }

        if (result_index < expected_results.Size() && 
            expected_results[result_index]["operation"].AsString() == "inf == 5") {
            bool result = infinite == finite;
            runner.AssertEqual(result, expected_results[result_index]["result"].AsBool(),
                             "Infinite == Finite");
            result_index++;
        }
    }
};

class GeneratorTester {
private:
    TestRunner& runner;

public:
    GeneratorTester(TestRunner& test_runner) : runner(test_runner) {}

    void RunTests(const JSONValue& test_cases) {
        runner.StartTestSuite("Generator Tests");

        for (size_t i = 0; i < test_cases.Size(); i++) {
            const JSONValue& test_case = test_cases[i];
            std::string test_name = test_case["name"].AsString();
            
            if (test_name == "fibonacci_generator") {
                TestFibonacciGenerator(test_case);
            } else if (test_name == "square_generator") {
                TestSquareGenerator(test_case);
            } else if (test_name == "constant_generator") {
                TestConstantGenerator(test_case);
            }
        }
    }

private:
    void TestFibonacciGenerator(const JSONValue& test_case) {
        std::vector<int> initial_data;
        for (size_t i = 0; i < test_case["initial_sequence"].Size(); i++) {
            initial_data.push_back(test_case["initial_sequence"][i].AsInt());
        }

        ArraySequence<int>* init_seq = new ArraySequence<int>(initial_data.data(), initial_data.size());

        LazySequence<int> fib_seq(FibonacciRule, init_seq);

        const JSONValue& expected_elements = test_case["expected_elements"];
        int iterations = test_case["iterations"].AsInt();

        for (int i = 0; i < iterations && i < static_cast<int>(expected_elements.Size()); i++) {
            int actual = fib_seq.Get(i);
            int expected = expected_elements[i].AsInt();
            runner.AssertEqual(actual, expected, 
                             "Fibonacci Generator Element " + std::to_string(i));
        }

        delete init_seq;
    }

    void TestSquareGenerator(const JSONValue& test_case) {
        std::vector<int> initial_data;
        for (size_t i = 0; i < test_case["initial_sequence"].Size(); i++) {
            initial_data.push_back(test_case["initial_sequence"][i].AsInt());
        }

        ArraySequence<int>* init_seq = new ArraySequence<int>(initial_data.data(), initial_data.size());

        LazySequence<int> square_seq(SquareRule, init_seq);

        const JSONValue& expected_elements = test_case["expected_elements"];
        int iterations = test_case["iterations"].AsInt();

        for (int i = 0; i < iterations && i < static_cast<int>(expected_elements.Size()); i++) {
            int actual = square_seq.Get(i);
            int expected = expected_elements[i].AsInt();
            runner.AssertEqual(actual, expected, 
                             "Square Generator Element " + std::to_string(i));
        }

        delete init_seq;
    }

    void TestConstantGenerator(const JSONValue& test_case) {
        std::vector<int> initial_data;
        for (size_t i = 0; i < test_case["initial_sequence"].Size(); i++) {
            initial_data.push_back(test_case["initial_sequence"][i].AsInt());
        }

        ArraySequence<int>* init_seq = new ArraySequence<int>(initial_data.data(), initial_data.size());
       
        LazySequence<int> constant_seq(ConstantRule, init_seq);

        const JSONValue& expected_elements = test_case["expected_elements"];
        int iterations = test_case["iterations"].AsInt();

        for (int i = 0; i < iterations && i < static_cast<int>(expected_elements.Size()); i++) {
            int actual = constant_seq.Get(i);
            int expected = expected_elements[i].AsInt();
            runner.AssertEqual(actual, expected, 
                             "Constant Generator Element " + std::to_string(i));
        }

        delete init_seq;
    }
};

class LazySequenceTester {
private:
    TestRunner& runner;

public:
    LazySequenceTester(TestRunner& test_runner) : runner(test_runner) {}

    void RunTests(const JSONValue& test_cases) {
        runner.StartTestSuite("LazySequence Tests");

        for (size_t i = 0; i < test_cases.Size(); i++) {
            const JSONValue& test_case = test_cases[i];
            std::string test_name = test_case["name"].AsString();
            
            if (test_name == "finite_lazy_sequence") {
                TestFiniteLazySequence(test_case);
            } else if (test_name == "infinite_lazy_sequence") {
                TestInfiniteLazySequence(test_case);
            }
        }
    }

private:
    void TestFiniteLazySequence(const JSONValue& test_case) {
        std::vector<int> initial_data;
        for (size_t i = 0; i < test_case["initial_data"].Size(); i++) {
            initial_data.push_back(test_case["initial_data"][i].AsInt());
        }

        LazySequence<int> seq(initial_data.data(), initial_data.size());

        const JSONValue& expected_results = test_case["expected_results"];

        for (size_t i = 0; i < expected_results.Size(); i++) {
            const JSONValue& operation = expected_results[i];
            std::string op_name = operation["operation"].AsString();
            
            if (op_name == "get_first") {
                int result = seq.GetFirst();
                runner.AssertEqual(result, operation["result"].AsInt(), "GetFirst Operation");
            } else if (op_name == "get_last") {
                int result = seq.GetLast();
                runner.AssertEqual(result, operation["result"].AsInt(), "GetLast Operation");
            } else if (op_name == "get_2") {
                int result = seq.Get(2);
                runner.AssertEqual(result, operation["result"].AsInt(), "Get Index 2 Operation");
            } else if (op_name == "length") {
                int result = seq.GetLength();
                runner.AssertEqual(result, operation["result"].AsInt(), "Length Operation");
            }
        }
    }

    void TestInfiniteLazySequence(const JSONValue& test_case) {
        std::vector<int> initial_data;
        for (size_t i = 0; i < test_case["initial_sequence"].Size(); i++) {
            initial_data.push_back(test_case["initial_sequence"][i].AsInt());
        }

        ArraySequence<int>* init_seq = new ArraySequence<int>(initial_data.data(), initial_data.size());
 
        LazySequence<int> fib_seq(FibonacciRule, init_seq);

        const JSONValue& test_elements = test_case["test_elements"];
        size_t expected_count = test_case["expected_materialized_count"].AsInt();

        for (size_t i = 0; i < test_elements.Size(); i++) {
            int actual = fib_seq.Get(i);
            int expected = test_elements[i].AsInt();
            runner.AssertEqual(actual, expected, 
                             "Infinite LazySequence Element " + std::to_string(i));
        }

        runner.AssertEqual(fib_seq.GetMaterializedCount(), expected_count,
                         "Materialized Elements Count");

        delete init_seq;
    }
};

int main() {
    try {
        std::cout << "=== Starting JSON-based Library Tests ===" << std::endl;

        TestConfig config;
        if (!config.LoadFromFile("test_config_bib.json")) {
            std::cerr << "Failed to load test configuration!" << std::endl;
            return 1;
        }

        TestRunner runner;
        const JSONValue& test_cases = config.GetTestCases();

        if (test_cases.HasKey("cardinal_tests")) {
            CardinalTester cardinal_tester(runner);
            cardinal_tester.RunTests(test_cases["cardinal_tests"]);
        }

        if (test_cases.HasKey("generator_tests")) {
            GeneratorTester generator_tester(runner);
            generator_tester.RunTests(test_cases["generator_tests"]);
        }

        if (test_cases.HasKey("lazy_sequence_tests")) {
            LazySequenceTester lazy_sequence_tester(runner);
            lazy_sequence_tester.RunTests(test_cases["lazy_sequence_tests"]);
        }

        runner.PrintResults();

        return runner.AllTestsPassed() ? 0 : 1;

    } catch (const std::exception& e) {
        std::cerr << "Test execution error: " << e.what() << std::endl;
        return 1;
    }
}