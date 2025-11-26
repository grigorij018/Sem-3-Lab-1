#ifndef SEQUENCE_UTILS_H
#define SEQUENCE_UTILS_H

#include "LazySequence.h"
#include <algorithm>

template<typename T>
class SequenceUtils {
public:
    static bool Contains(LazySequence<T>* sequence, const T& value) {
        for (int i = 0; i < sequence->GetLength(); i++) {
            if (sequence->Get(i) == value) {
                return true;
            }
        }
        return false;
    }

    static std::vector<int> FindAll(LazySequence<T>* sequence, const T& value) {
        std::vector<int> positions;
        for (int i = 0; i < sequence->GetLength(); i++) {
            if (sequence->Get(i) == value) {
                positions.push_back(i);
            }
        }
        return positions;
    }

    static LazySequence<T>* Filter(LazySequence<T>* sequence, bool (*predicate)(T)) {
        ArraySequence<T>* filtered = new ArraySequence<T>();
        for (int i = 0; i < sequence->GetLength(); i++) {
            T element = sequence->Get(i);
            if (predicate(element)) {
                filtered->Append(element);
            }
        }
        return new LazySequence<T>(filtered);
    }
    
    static int CountIf(LazySequence<T>* sequence, bool (*predicate)(T)) {
        int count = 0;
        for (int i = 0; i < sequence->GetLength(); i++) {
            if (predicate(sequence->Get(i))) {
                count++;
            }
        }
        return count;
    }
};

#endif