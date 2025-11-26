#include "InteractiveTester.h"
#include <iostream>

int main(int argc, char* argv[]) {
    InteractiveTester tester;
    
    if (argc > 1) {
        tester.RunFromConfig(argv[1]);
    } else {
        std::cout << "=== ТЕСТИРОВАНИЕ АЛГОРИТМОВ ===" << std::endl;
        std::cout << "Использование:\n";
        std::cout << "  " << argv[0] << " config.txt  - запуск тестов из файла\n";
        std::cout << "  " << argv[0] << "             - интерактивный режим\n\n";
        
        tester.RunManualTests();
    }
    
    return 0;
}