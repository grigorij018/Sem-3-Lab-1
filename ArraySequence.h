#ifndef ARRAY_SEQUENCE_H
#define ARRAY_SEQUENCE_H

#include "Sequence.h"
#include <algorithm>
#include <vector>

template <typename T>
class dynamic_array {
private:
    int m_size;
    int m_capacity;
    T* m_data;

public:
    dynamic_array() : m_size(0), m_capacity(0), m_data(nullptr) {}

    dynamic_array(const dynamic_array& other) : m_size(other.m_size), m_capacity(other.m_size) {
        m_data = new T[m_size];
        std::copy(other.m_data, other.m_data + m_size, m_data);
    }

    dynamic_array(int size) : m_size(size), m_capacity(size) {
        if (size != 0)
            m_data = new T[size];
        else
            m_data = nullptr;
    }

    dynamic_array(T* arr, int count) : m_size(count), m_capacity(count) {
        if (count != 0) {
            m_data = new T[count];
            std::copy(arr, arr + count, m_data);
        } else {
            m_data = nullptr;
        }
    }

    ~dynamic_array() {
        delete[] m_data;
    }

    T Get(int index) const {
        if (index < 0 || index >= m_size)
            throw IndexOutOfRange();
        return m_data[index];
    }

    void Set(int index, T value) {
        if (index < 0 || index >= m_size)
            throw IndexOutOfRange();
        m_data[index] = value;
    }

    int GetSize() const { return m_size; }

    void Resize(int new_size) {
        T* new_data = new T[new_size];
        int elements_to_copy = std::min(m_size, new_size);
        for (int i = 0; i < elements_to_copy; i++) {
            new_data[i] = m_data[i];
        }
        delete[] m_data;
        m_data = new_data;
        m_size = new_size;
        m_capacity = new_size;
    }
};

template <class T>
class ArraySequence : public Sequence<T>, public ICollection<T> {
private:
    dynamic_array<T>* items;

public:
    ArraySequence() {
        items = new dynamic_array<T>(0);
    }

    ArraySequence(T* arr, int count) {
        items = new dynamic_array<T>(arr, count);
    }

    ArraySequence(const ArraySequence& other) {
        items = new dynamic_array<T>(*other.items);
    }

    ~ArraySequence() {
        delete items;
    }

    Sequence<T>* RemoveAt(int index) override {
        if (index < 0 || index >= items->GetSize()) {
            throw IndexOutOfRange();
        }
    
        ArraySequence<T>* newSequence = new ArraySequence<T>();
        for (int i = 0; i < items->GetSize(); ++i) {
            if (i != index) {
                newSequence->Append(items->Get(i));
            }
        }
    
        return newSequence;
    }

    /*void RemoveAt(int index) override {
        if (index < 0 || index >= items->GetSize()) {
            throw IndexOutOfRange();
        }
        
        dynamic_array<T>* newItems = new dynamic_array<T>(items->GetSize() - 1);
        for (int i = 0, j = 0; i < items->GetSize(); ++i) {
            if (i != index) {
                newItems->Set(j++, items->Get(i));
            }
        }
        
        delete items;
        items = newItems;
    }*/

    T GetFirst() const override {
        if (items->GetSize() == 0)
            throw IndexOutOfRange();
        return items->Get(0);
    }

    T GetLast() const override {
        if (items->GetSize() == 0)
            throw IndexOutOfRange();
        return items->Get(items->GetSize() - 1);
    }

    T Get(size_t index) const override {
        if (index >= static_cast<size_t>(items->GetSize()))
            throw IndexOutOfRange();
        return items->Get(static_cast<int>(index));
    }

    size_t GetCount() const override {
        return static_cast<size_t>(items->GetSize());
    }

    int GetLength() const override {
        return items->GetSize();
    }

    Sequence<T>* Append(T item) override {
        items->Resize(items->GetSize() + 1);
        items->Set(items->GetSize() - 1, item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        items->Resize(items->GetSize() + 1);
        for (int i = items->GetSize() - 1; i > 0; --i) {
            items->Set(i, items->Get(i - 1));
        }
        items->Set(0, item);
        return this;
    }

    Sequence<T>* InsertAt(T item, int index) override {
        if (index < 0 || index > items->GetSize())
            throw IndexOutOfRange();
        items->Resize(items->GetSize() + 1);
        for (int i = items->GetSize() - 1; i > index; --i) {
            items->Set(i, items->Get(i - 1));
        }
        items->Set(index, item);
        return this;
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        if (start < 0 || end >= items->GetSize() || start > end)
            throw IndexOutOfRange();
        ArraySequence<T>* result = new ArraySequence<T>();
        for (int i = start; i <= end; ++i)
            result->Append(items->Get(i));
        return result;
    }

    Sequence<T>* Concat(Sequence<T>* list) override {
        ArraySequence<T>* result = new ArraySequence<T>();
        for (int i = 0; i < this->GetLength(); ++i)
            result->Append(this->Get(i));
        for (int i = 0; i < list->GetLength(); ++i)
            result->Append(list->Get(i));
        return result;
    }

    /*Sequence<T>* Instance() override {
        return this;
    }*/

    Sequence<T>* Clone() const override {
        return new ArraySequence<T>(*this);
    }
};

#endif