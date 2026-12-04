#include "vector_impl.h"

Vector::Vector(size_t size)
    : data_(size > 0 ? new int[size]{} : nullptr), size_(size), capacity_(size) {}

Vector::Vector(std::initializer_list<int> list)
    : data_((list.size() > 0) ? new int[list.size()] : nullptr),
      size_(list.size()),
      capacity_(list.size()) {
    size_t i{0};
    for (int el : list) {
        data_[i++] = el;
    }
}

Vector::Vector(const Vector& other) 
    : data_(other.capacity_ > 0 ? new int[other.capacity_] : nullptr),
      size_(other.size_),
      capacity_(other.capacity_){
    for (size_t i{0}; i < size_; ++i) {
        data_[i] = other.data_[i];
    }
}


void Vector::Swap(Vector& other) {
    std::swap(data_, other.data_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}

Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        Vector temp(other);
        Swap(temp);
    }
    return *this;
}

Vector::~Vector() {
    delete[] data_;
}

void Vector::PushBack(int element) {
    if (capacity_ == 0) {
        Reserve(1);
    }
    if (size_ >= capacity_) {
        Reserve(2 * capacity_);
    }
    data_[size_] = element;
    ++size_;
}

void Vector::PopBack() {
    if (size_ > 0) {
        --size_; 
        data_[size_] = 0;
    }
}

void Vector::Clear() {
    for (size_t i{0}; i < size_; ++i) {
        data_[i] = 0;
    }
    size_ = 0;
}



void Vector::Reserve(size_t new_capacity) {
    if (capacity_ < new_capacity) {
        int* new_data = new int[new_capacity];
        for (size_t i{0}; i < size_; ++i) {
            new_data[i] = data_[i];
        }
        delete[] data_;
        data_ = new_data;
        capacity_ = new_capacity;
    }
}

int& Vector::operator[](size_t index) {
    return data_[index];
}

const int& Vector::operator[](size_t index) const {
    return data_[index];
}

int& Vector::At(size_t index) {
    if (index < size_) {
        return data_[index];
    } else {
        throw std::out_of_range("Error: index out of range");
    }
}

const int& Vector::At(size_t index) const {
    if (index < size_) {
        return data_[index];
    }
    else {
        throw std::out_of_range("Error: index out of range");
    }
}

size_t Vector::Size() const{
    return size_;
}

size_t Vector::Capacity() const{
    return capacity_;
}

std::ostream& operator<<(std::ostream& out, const Vector& v) {
    out << '[';
    bool isFirst{true};
    for (size_t i{0}; i < v.Size(); ++i) {
        if (!isFirst) {
            out << ", ";
        }
        out << v[i];
        isFirst = false;
    }
    out << ']';
    return out;
}