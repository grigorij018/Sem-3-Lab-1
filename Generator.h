#ifndef GENERATOR_H
#define GENERATOR_H

#include "Cardinal.h"
#include "Sequence.h"
#include "ArraySequence.h"
#include "Exceptions.h"
#include <functional>
#include <queue>
#include <optional>

template <class T>
class LazySequence;

template <class T>
class Generator {
private:
    LazySequence<T>* owner;
    std::function<T(Sequence<T>*)> generation_rule;
    Sequence<T>* initial_sequence;
    size_t current_index;
    std::queue<std::pair<size_t, T>> modifications;
    std::queue<std::pair<size_t, std::string>> operations;
    std::queue<T> operation_values;
    
public:
    Generator(LazySequence<T>* owner_seq, std::function<T(Sequence<T>*)> rule, Sequence<T>* init_seq = nullptr) 
        : owner(owner_seq), generation_rule(rule), current_index(0) {
        if (init_seq) {
            initial_sequence = init_seq->Clone();
        } else {
            initial_sequence = new ArraySequence<T>();
        }
    }
    
    ~Generator() {
        delete initial_sequence;
    }
    
    Generator(const Generator& other) = delete;
    Generator& operator=(const Generator& other) = delete;
    
    T GetNext() {
        while (!operations.empty() && operations.front().first == current_index) {
            auto operation = operations.front();
            operations.pop();
        
            if (operation.second == "remove") {
                current_index++;
                operation_values.pop();
                continue;
            } else if (operation.second == "insert") {
                T inserted_value = operation_values.front();
                operation_values.pop();
                current_index++;
                return inserted_value;
            }
        }

        while (!modifications.empty() && modifications.front().first == current_index) {
            T modified_value = modifications.front().second;
            modifications.pop();
            current_index++;
            return modified_value;
        }
        
        T next_value;
        if (current_index < initial_sequence->GetLength()) {
            next_value = initial_sequence->Get(current_index);
        } else {
            Sequence<T>* context = owner->GetMaterializedSequence();
            try {
                next_value = generation_rule(context);
            } catch (...) {
                delete context;
                throw;
            }
            delete context;
        }
        
        current_index++;
        return next_value;
    }
    
    bool HasNext() const {
        return owner->GetCardinalLength().IsInfinite() || current_index < owner->GetCardinalLength().GetFiniteValue();
    }
    
    std::optional<T> TryGetNext() {
        try {
            return GetNext();
        } catch (const std::exception&) {
            return std::nullopt;
        }
    }
    
    void AddModification(size_t index, T value) {
        modifications.push({index, value});
    }
    
    void Reset() {
        current_index = 0;
        while (!modifications.empty()) {
            modifications.pop();
        }
    }
    
    std::function<T(Sequence<T>*)> GetGenerationRule() const {
        return generation_rule;
    }
    
    size_t GetCurrentIndex() const {
        return current_index;
    }

    void AddRemoveOperation(size_t index) {
        operations.push({index, "remove"});
        operation_values.push(T()); 
    }
    
    void AddInsertOperation(size_t index, T value) {
        operations.push({index, "insert"});
        operation_values.push(value);
    }
};

#endif