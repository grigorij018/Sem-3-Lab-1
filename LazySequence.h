#ifndef LAZY_SEQUENCE_H
#define LAZY_SEQUENCE_H

#include "Cardinal.h"
#include "Generator.h"
#include "ArraySequence.h"
#include "Exceptions.h"
#include <functional>
#include <vector>
#include <memory>

template <class T>
class LazySequence : public Sequence<T> {
private:
    mutable Sequence<T>* materialized;
    Generator<T>* generator;
    Cardinal length;
    bool is_finite;
    
    Generator<T>* CreateDefaultGenerator() {
        return new Generator<T>(this, std::function<T(Sequence<T>*)>([](Sequence<T>* ctx) -> T { 
            throw IndexOutOfRange(); 
            return T();
        }));
    }
    
public:
    LazySequence() : length(Cardinal::Zero()), is_finite(true) {
        materialized = new ArraySequence<T>();
        generator = CreateDefaultGenerator();
    }
    
    LazySequence(T* items, int count) : length(Cardinal(static_cast<size_t>(count))), is_finite(true) {
        materialized = new ArraySequence<T>(items, count);
        generator = CreateDefaultGenerator();
    }
    
    LazySequence(Sequence<T>* seq) : length(Cardinal(static_cast<size_t>(seq->GetLength()))), is_finite(true) {
        materialized = seq->Clone();
        generator = CreateDefaultGenerator();
    }
    
    LazySequence(T (*rule)(Sequence<T>*), Sequence<T>* initial) 
        : length(Cardinal::Infinite()), is_finite(false) {
        materialized = new ArraySequence<T>();
        generator = new Generator<T>(this, std::function<T(Sequence<T>*)>(rule), initial);
    }

    LazySequence(std::function<T(Sequence<T>*)> rule, Sequence<T>* initial)
        : length(Cardinal::Infinite()), is_finite(false) {
        materialized = new ArraySequence<T>();
        generator = new Generator<T>(this, rule, initial);
    }
    
    LazySequence(const LazySequence<T>& other) {
        materialized = other.materialized->Clone();
        length = other.length;
        is_finite = other.is_finite;
        generator = new Generator<T>(this, other.generator->GetGenerationRule(), materialized);
    }
    
    ~LazySequence() {
        delete materialized;
        delete generator;
    }
    
    T GetFirst() const override {
        if (GetLength() == 0) throw IndexOutOfRange();
        return Get(0);
    }
    
    T GetLast() const override {
        if (is_finite) {
            int len = GetLength();
            if (len == 0) throw IndexOutOfRange();
            return Get(len - 1);
        }
        throw std::runtime_error("Cannot get last element of infinite sequence");
    }
    
    T Get(size_t index) const override {
        if (is_finite && index >= static_cast<size_t>(GetLength())) {
            throw IndexOutOfRange();
        }
        
        if (index < materialized->GetLength()) {
            return materialized->Get(index);
        }
        
        while (materialized->GetLength() <= index) {
            if (!generator->HasNext()) {
                throw IndexOutOfRange();
            }
            T next_element = generator->GetNext();
            const_cast<LazySequence<T>*>(this)->materialized->Append(next_element);
        }
        
        return materialized->Get(index);
    }
    
    Sequence<T>* RemoveAt(int index) override {
        if (is_finite) {
            int len = GetLength();
            if (index < 0 || index >= len) throw IndexOutOfRange();
        }
    
        LazySequence<T>* new_sequence = new LazySequence<T>(*this);
  
        new_sequence->generator->AddRemoveOperation(static_cast<size_t>(index));
        
        if (new_sequence->is_finite) {
            new_sequence->length = Cardinal(new_sequence->length.GetFiniteValue() - 1);
        }
    
        return new_sequence;
    }
    
    int GetLength() const override {
        if (is_finite) return static_cast<int>(length.GetFiniteValue());
        throw std::runtime_error("Infinite sequence has no finite length");
    }
    
    Sequence<T>* GetSubsequence(int start, int end) const override {
        if (is_finite) {
            int len = GetLength();
            if (start < 0 || end >= len || start > end) {
                throw IndexOutOfRange();
            }
        }
        
        ArraySequence<T>* result = new ArraySequence<T>();
        for (int i = start; i <= end; ++i) {
            result->Append(Get(i));
        }
        return result;
    }
    
    Sequence<T>* Append(T item) override {
        if (is_finite) {
            length = length + Cardinal(static_cast<size_t>(1));
        }
        materialized->Append(item);
        return this;
    }
    
    Sequence<T>* Prepend(T item) override {
        if (is_finite) {
            length = length + Cardinal(static_cast<size_t>(1));
        }
        materialized->Prepend(item);
        return this;
    }
    
    Sequence<T>* InsertAt(T item, int index) override {
        if (is_finite) {
            int len = GetLength();
            if (index < 0 || index > len) throw IndexOutOfRange();
            length = length + Cardinal(static_cast<size_t>(1));
        }
        
        materialized->InsertAt(item, index);
        return this;
    }
    
    Sequence<T>* Concat(Sequence<T>* list) override {
        LazySequence<T>* result = new LazySequence<T>(*this);
        
        if (!is_finite) {
            return result;
        }
        
        for (int i = 0; i < list->GetLength(); ++i) {
            result->Append(list->Get(i));
        }
        
        return result;
    }
    
    Sequence<T>* Clone() const override {
        return new LazySequence<T>(*this);
    }
    
    Cardinal GetCardinalLength() const {
        return length;
    }
    
    size_t GetMaterializedCount() const {
        return materialized->GetLength();
    }
    
    Sequence<T>* GetMaterializedSequence() const {
        return materialized->Clone();
    }
    
    template<class T2>
    LazySequence<T2>* Map(T2 (*mapper)(T)) {
        ArraySequence<T2>* mapped = new ArraySequence<T2>();
        for (int i = 0; i < materialized->GetLength(); ++i) {
            mapped->Append(mapper(materialized->Get(i)));
        }
        
        return new LazySequence<T2>(mapped);
    }
    
    template<class T2>
    T2 Reduce(T2 (*reducer)(T2, T), T2 initial) {
        T2 result = initial;
        for (int i = 0; i < materialized->GetLength(); ++i) {
            result = reducer(result, materialized->Get(i));
        }
        return result;
    }
    
    LazySequence<T>* Where(bool (*predicate)(T)) {
        ArraySequence<T>* filtered = new ArraySequence<T>();
        for (int i = 0; i < materialized->GetLength(); ++i) {
            T element = materialized->Get(i);
            if (predicate(element)) {
                filtered->Append(element);
            }
        }
        
        return new LazySequence<T>(filtered);
    }
};

#endif