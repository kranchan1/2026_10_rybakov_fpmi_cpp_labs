#pragma once
#include <iostream>
#include <initializer_list>
#include <algorithm>
#include <stdexcept>

class Vector {
private:
    int* data_ = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;

public:
    Vector() = default;
    explicit Vector(size_t size);
    Vector(std::initializer_list<int> list);
    Vector(const Vector&);
    Vector& operator=(const Vector& other);
    ~Vector();


    void Swap(Vector& other);
    void PushBack(int element);
    void PopBack();
    void Clear();
    void Reserve(size_t new_capacity);

    int& operator[](size_t index);
    const int& operator[](size_t index) const;

    int& At(size_t index);
    const int& At(size_t index) const;


    size_t Size() const;
    size_t Capacity() const;    
};

std::ostream& operator<<(std::ostream& out, const Vector& v);