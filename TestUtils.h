#ifndef TEST_UTILS_H
#define TEST_UTILS_H

#include "LazySequence.h"
#include "ArraySequence.h"
#include <vector>
#include <string>

class TestUtils {
public:
    template<typename T>
    static LazySequence<T>* CreateLazySequenceFromVector(const std::vector<T>& data) {
        ArraySequence<T>* arraySeq = new ArraySequence<T>();
        for (const auto& item : data) {
            arraySeq->Append(item);
        }
        LazySequence<T>* lazySeq = new LazySequence<T>(arraySeq);
        delete arraySeq;
        return lazySeq;
    }

    static LazySequence<char>* CreateLazySequenceFromString(const std::string& data) {
        ArraySequence<char>* arraySeq = new ArraySequence<char>();
        for (char c : data) {
            arraySeq->Append(c);
        }
        LazySequence<char>* lazySeq = new LazySequence<char>(arraySeq);
        delete arraySeq;
        return lazySeq;
    }
};

#endif