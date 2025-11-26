#include <iostream>
#include "LazySequence.h"
#include "ArraySequence.h"

int FibonacciRule(Sequence<int>* context) {
    int n = context->GetLength();
    if (n == 0) return 0;
    if (n == 1) return 1;
    return context->Get(n - 1) + context->Get(n - 2);
}

int SquareRule(Sequence<int>* context) {
    int n = context->GetLength();
    return n * n;
}

int main() {
    try {
        std::cout << "=== Testing LazySequence ===" << std::endl;
        
        std::cout << "\n1. Simple array sequence:" << std::endl;
        int data[] = {1, 2, 3, 4, 5};
        LazySequence<int> simple_seq(data, 5);
        
        for (int i = 0; i < simple_seq.GetLength(); ++i) {
            std::cout << simple_seq.Get(i) << " ";
        }
        std::cout << std::endl;
        
        std::cout << "\n2. Fibonacci sequence (first 10 numbers):" << std::endl;
        int initial[] = {0, 1};
        ArraySequence<int>* init_seq = new ArraySequence<int>(initial, 2);
        
        std::function<int(Sequence<int>*)> fib_rule = FibonacciRule;
        LazySequence<int> fib_seq(fib_rule, init_seq);
        
        for (int i = 0; i < 10; ++i) {
            std::cout << fib_seq.Get(i) << " ";
        }
        std::cout << std::endl;
        std::cout << "Materialized elements: " << fib_seq.GetMaterializedCount() << std::endl;
        
        std::cout << "\n3. Squares sequence (first 8 numbers):" << std::endl;
        int square_init[] = {0};
        ArraySequence<int>* square_init_seq = new ArraySequence<int>(square_init, 1);
        
        std::function<int(Sequence<int>*)> square_rule = SquareRule;
        LazySequence<int> square_seq(square_rule, square_init_seq);
        
        for (int i = 0; i < 8; ++i) {
            std::cout << square_seq.Get(i) << " ";
        }
        std::cout << std::endl;
        std::cout << "Materialized elements: " << square_seq.GetMaterializedCount() << std::endl;
        
        std::cout << "\n4. Lazy loading demonstration:" << std::endl;
        std::function<int(Sequence<int>*)> lazy_rule = [](Sequence<int>* ctx) -> int {
            int n = ctx->GetLength();
            std::cout << "[computing element " << n << "] ";
            return n * 10;
        };
        
        LazySequence<int> lazy_seq(lazy_rule, new ArraySequence<int>());
        
        std::cout << "Get element 3: " << lazy_seq.Get(3) << std::endl;
        std::cout << "Get element 5: " << lazy_seq.Get(5) << std::endl;
        std::cout << "Get element 2: " << lazy_seq.Get(2) << std::endl;
        std::cout << "Materialized elements: " << lazy_seq.GetMaterializedCount() << std::endl;

        delete init_seq;
        delete square_init_seq;
        
        std::cout << "\n=== All tests completed successfully! ===" << std::endl;
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}