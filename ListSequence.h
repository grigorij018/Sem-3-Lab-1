#ifndef LIST_SEQUENCE_H
#define LIST_SEQUENCE_H

#include "Sequence.h"

template <typename T>
class LinkedList {
private:
    struct Node {
        T data;
        Node* next;

        Node(T data) : data(data), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int length;

    Node* GetNode(int index) const {
        if (index < 0 || index >= length)
            throw IndexOutOfRange();
        Node* current = head;
        for (int i = 0; i < index; ++i)
            current = current->next;
        return current;
    }

public:
    LinkedList(T* items, int count) : head(nullptr), tail(nullptr), length(0) {
        for (int i = 0; i < count; ++i) {
            Append(items[i]);
        }
    }

    LinkedList() : head(nullptr), tail(nullptr), length(0) {}

    LinkedList(const LinkedList<T>& other) : LinkedList() {
        Node* current = other.head;
        while (current != nullptr) {
            Append(current->data);
            current = current->next;
        }
    }

    ~LinkedList() {
        Node* current = head;
        while (current != nullptr) {
            Node* next = current->next;
            delete current;
            current = next;
        }
    }

    T GetFirst() const {
        if (length == 0)
            throw IndexOutOfRange();
        return head->data;
    }

    T GetLast() const {
        if (length == 0)
            throw IndexOutOfRange();
        return tail->data;
    }

    T Get(int index) const {
        if (index < 0 || index >= length)
            throw IndexOutOfRange();
        return GetNode(index)->data;
    }

    LinkedList<T>* GetSubList(int StartIndex, int EndIndex) const {
        if (StartIndex < 0 || EndIndex >= length || StartIndex > EndIndex)
            throw IndexOutOfRange();
        LinkedList<T>* sublist = new LinkedList<T>();
        for (int i = StartIndex; i <= EndIndex; ++i) {
            sublist->Append(Get(i));
        }
        return sublist;
    }

    int GetLength() const {
        return length;
    }

    void Append(T item) {
        Node* newNode = new Node(item);
        if (length == 0) {
            head = tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        ++length;
    }

    void RemoveAt(int index) {
        if (index < 0 || index >= length) {
            throw IndexOutOfRange();
        }
        
        if (index == 0) {
            Node* temp = head;
            head = head->next;
            delete temp;
            if (head == nullptr) {
                tail = nullptr;
            }
        } else {
            Node* prev = GetNode(index - 1);
            Node* toDelete = prev->next;
            prev->next = toDelete->next;
            if (toDelete == tail) {
                tail = prev;
            }
            delete toDelete;
        }
        
        length--;
    }

    void Prepend(T item) {
        Node* newNode = new Node(item);
        if (length == 0) {
            head = tail = newNode;
        } else {
            newNode->next = head;
            head = newNode;
        }
        ++length;
    }

    void InsertAt(T item, int index) {
        if (index < 0 || index > length)
            throw IndexOutOfRange();
        if (index == 0) {
            Prepend(item);
        } else if (index == length) {
            Append(item);
        } else {
            Node* prev = GetNode(index - 1);
            Node* newNode = new Node(item);
            newNode->next = prev->next;
            prev->next = newNode;
            ++length;
        }
    }

    LinkedList<T>* Concat(LinkedList<T>* list) const {
        LinkedList<T>* result = new LinkedList<T>(*this);
        Node* current = list->head;
        while (current != nullptr) {
            result->Append(current->data);
            current = current->next;
        }
        return result;
    }
};

template <class T>
class ListSequence : public Sequence<T>, public ICollection<T> {
private:
    LinkedList<T>* list;

public:
    ListSequence() {
        list = new LinkedList<T>();
    }

    ListSequence(T* items, int count) {
        list = new LinkedList<T>(items, count);
    }

    ListSequence(const LinkedList<T>& OtherList) {
        list = new LinkedList<T>(OtherList);
    }

    ~ListSequence() {
        delete list;
    }

    Sequence<T>* RemoveAt(int index) override {
        if (index < 0 || index >= GetLength()) {
            throw IndexOutOfRange();
        }
    
        ListSequence<T>* newSequence = new ListSequence<T>();
        for (int i = 0; i < GetLength(); ++i) {
            if (i != index) {
                newSequence->Append(Get(i));
            }
        }
    
        return newSequence;
    }

    T GetFirst() const override {
        return list->GetFirst();
    }

    T GetLast() const override {
        return list->GetLast();
    }

    T Get(size_t index) const override {
        if (index >= static_cast<size_t>(list->GetLength()))
            throw IndexOutOfRange();
        return list->Get(static_cast<int>(index));
    }

    size_t GetCount() const override {
        return list->GetLength();
    }

    int GetLength() const override {
        return list->GetLength();
    }

    Sequence<T>* GetSubsequence(int start, int end) const override {
        if (start < 0 || end >= GetLength() || start > end)
            throw IndexOutOfRange();
        LinkedList<T>* subList = list->GetSubList(start, end);
        return new ListSequence<T>(*subList);
    }

    Sequence<T>* Append(T item) override {
        list->Append(item);
        return this;
    }

    Sequence<T>* Prepend(T item) override {
        list->Prepend(item);
        return this;
    }

    Sequence<T>* InsertAt(T item, int index) override {
        list->InsertAt(item, index);
        return this;
    }

    Sequence<T>* Concat(Sequence<T>* other) override {
        ListSequence<T>* result = new ListSequence<T>();
        for (int i = 0; i < this->GetLength(); ++i)
            result->Append(this->Get(i));
        for (int i = 0; i < other->GetLength(); ++i)
            result->Append(other->Get(i));
        return result;
    }

    Sequence<T>* Instance() override {
        return this;
    }

    Sequence<T>* Clone() const override {
        ListSequence<T>* clone = new ListSequence<T>();
        for (int i = 0; i < this->GetLength(); ++i) {
            clone->Append(this->Get(i));
        }
        return clone;
    }
};

#endif