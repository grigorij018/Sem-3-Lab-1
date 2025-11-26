#ifndef SEQUENCE_H
#define SEQUENCE_H

#include "Exceptions.h"
#include <cstddef>

template <typename T>
class ICollection {
public:
    virtual T Get(size_t index) const = 0;
    virtual size_t GetCount() const = 0;
    virtual ~ICollection() = default;
};

template <class T>
class Sequence {
public:
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(size_t index) const = 0;
    virtual Sequence<T>* RemoveAt(int index) = 0;
    virtual int GetLength() const = 0;
    virtual Sequence<T>* GetSubsequence(int start, int end) const = 0;
    virtual Sequence<T>* Append(T item) = 0;
    virtual Sequence<T>* Prepend(T item) = 0;
    virtual Sequence<T>* InsertAt(T item, int index) = 0;
    virtual Sequence<T>* Concat(Sequence<T>* list) = 0;
    virtual Sequence<T>* Clone() const = 0;
    virtual ~Sequence() = default;
};

#endif