#pragma once
#include <cstddef>
#include <memory>
#include <utility>
#include <stdexcept>
#include <limits>

template<class T>
class Array {
    std::unique_ptr<T[]> data_;
    std::size_t size_ = 0;
    std::size_t capacity_ = 0;

    void grow() {
        if (capacity_ > std::numeric_limits<std::size_t>::max() / 2)
            throw std::length_error("массив слишком велик");
        std::size_t next = capacity_ == 0 ? 4 : capacity_ * 2;
        auto buffer = std::make_unique<T[]>(next);
        for (std::size_t i = 0; i < size_; ++i)
            buffer[i] = std::move(data_[i]);
        data_ = std::move(buffer);
        capacity_ = next;
    }

public:
    explicit Array(std::size_t count = 0)
        : data_(count ? std::make_unique<T[]>(count) : nullptr),
          size_(count), capacity_(count) {}

    Array(Array&& other) noexcept
        : data_(std::move(other.data_)), size_(std::exchange(other.size_, 0)),
          capacity_(std::exchange(other.capacity_, 0)) {}
    Array& operator=(Array&& other) noexcept {
        if (this != &other) {
            data_ = std::move(other.data_);
            size_ = std::exchange(other.size_, 0);
            capacity_ = std::exchange(other.capacity_, 0);
        }
        return *this;
    }

    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    T* data() { return data_.get(); }
    const T* data() const { return data_.get(); }
    T* begin() { return data(); }
    T* end() { return size_ ? data() + size_ : data(); }
    T& operator[](std::size_t index) { return data_[index]; }
    const T& operator[](std::size_t index) const { return data_[index]; }

    void push(T value) { insert(size_, std::move(value)); }
    void insert(std::size_t index, T value) {
        if (index > size_) throw std::out_of_range("индекс вне диапазона");
        if (size_ == capacity_) grow();
        for (std::size_t i = size_; i > index; --i)
            data_[i] = std::move(data_[i - 1]);
        data_[index] = std::move(value);
        ++size_;
    }

    void swapItems(std::size_t a, std::size_t b) {
        T temp = std::move(data_[a]);
        data_[a] = std::move(data_[b]);
        data_[b] = std::move(temp);
    }
    void sift(std::size_t root, std::size_t count) {
        while (root < count / 2) {
            std::size_t child = root * 2 + 1;
            if (child + 1 < count && data_[child] < data_[child + 1]) ++child;
            if (!(data_[root] < data_[child])) break;
            swapItems(root, child);
            root = child;
        }
    }
    void sort() {
        for (std::size_t i = size_ / 2; i > 0; --i) sift(i - 1, size_);
        for (std::size_t i = size_; i > 1; --i) {
            swapItems(0, i - 1);
            sift(0, i - 1);
        }
    }
    bool containsSorted(const T& value) const {
        std::size_t left = 0, right = size_;
        while (left < right) {
            std::size_t mid = left + (right - left) / 2;
            if (data_[mid] == value) return true;
            if (data_[mid] < value) left = mid + 1;
            else right = mid;
        }
        return false;
    }
};
