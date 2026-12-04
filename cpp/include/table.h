#pragma once
#include <cstdint>
#include <string>
#include <memory>
#include <utility>
#include <stdexcept>
#include <limits>

enum class Method { Linear, Double };
template<class T> class HashTable {
    enum class State { Empty, Active, Deleted };
    struct Slot { std::string key; T value{}; State state = State::Empty; };
    std::size_t capacity_, size_ = 0, used_ = 0;
    Method method_;
    std::unique_ptr<Slot[]> slots_;
    std::size_t gcd(std::size_t a, std::size_t b) {
        while (b != 0) {
            std::size_t r = a % b;
            a = b;
            b = r;
        }
        return a;
    }
    std::size_t locate(const std::string& key) {
        const std::size_t none = capacity_;
        std::uint64_t hash = UINT64_C(14695981039346656037), second = 5381;
        for (unsigned char c : key) {
            hash = (hash ^ c) * UINT64_C(1099511628211);
            if (method_ == Method::Double) second = second * 33 + c;
        }
        std::size_t at = hash % capacity_, step = 1, deleted = none;
        if (method_ == Method::Double) {
            step += second % (capacity_ - 1);
            while (gcd(step, capacity_) != 1) ++step;
        }
        for (std::size_t i = 0; i < capacity_; ++i) {
            ++probes;
            const auto& cell = slots_[at];
            if (cell.state == State::Empty) return deleted == none ? at : deleted;
            if (cell.state == State::Active && cell.key == key) return at;
            if (cell.state == State::Deleted && deleted == none) deleted = at;
            at = (at + step) % capacity_;
        }
        if (deleted == none) throw std::logic_error("таблица заполнена");
        return deleted;
    }
    void rebuild(std::size_t capacity) {
        HashTable next(capacity, method_);
        for (std::size_t i = 0; i < capacity_; ++i) {
            auto& cell = slots_[i];
            if (cell.state == State::Active) {
                auto at = next.locate(cell.key);
                next.slots_[at] = std::move(cell);
            }
        }
        next.size_ = next.used_ = size_;
        next.probes += probes;
        *this = std::move(next);
    }
public:
    std::uint64_t probes = 0;
    explicit HashTable(std::size_t capacity = 10, Method method = Method::Double)
        : capacity_(capacity), method_(method), slots_(std::make_unique<Slot[]>(capacity)) {
        if (capacity < 2) throw std::invalid_argument("малая ёмкость");
    }
    std::size_t size() const { return size_; }
    std::size_t capacity() const { return capacity_; }
    T* get(const std::string& key) {
        auto& cell = slots_[locate(key)];
        return cell.state == State::Active ? &cell.value : nullptr;
    }
    void put(const std::string& key, T value) {
        auto& cell = slots_[locate(key)];
        if (cell.state == State::Active) { cell.value = std::move(value); return; }
        if (cell.state == State::Empty) ++used_;
        cell = Slot{key, std::move(value), State::Active};
        ++size_;
        if (size_ >= capacity_ - capacity_ / 10) {
            if (capacity_ > std::numeric_limits<std::size_t>::max() / 2) throw std::length_error("таблица слишком велика");
            rebuild(capacity_ * 2);
        } else if (used_ >= capacity_ - capacity_ / 50) rebuild(capacity_);
    }
    void erase(const std::string& key) {
        auto& cell = slots_[locate(key)];
        if (cell.state == State::Active) {
            cell = Slot{};
            cell.state = State::Deleted;
            --size_;
        }
    }
    template<class F> void forEachKey(F f) const {
        for (std::size_t i = 0; i < capacity_; ++i)
            if (slots_[i].state == State::Active) f(slots_[i].key);
    }
};
