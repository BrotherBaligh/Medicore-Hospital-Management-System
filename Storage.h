#pragma once
#include "Exceptions.h"

template <typename T>
class Storage {
private:
    T* data;
    int count;
    int capacity;

public:
    Storage(int cap = 100) : count(0), capacity(cap) {
        data = new T[capacity];
    }

    ~Storage() { delete[] data; }

    void add(const T& item) {
        if (count < capacity) {
            *(data + count) = item;
            count++;
        }
    }

    int size() const { return count; }

    T* get(int index) const {
        if (index >= 0 && index < count) return (data + index);
        return nullptr;
    }

    void removeByIndex(int index) {
        if (index >= 0 && index < count) {
            for (int i = index; i < count - 1; i++) {
                *(data + i) = *(data + i + 1);
            }
            count--;
        }
    }

    T* getAll() const { return data; }
    void clear() { count = 0; }
};