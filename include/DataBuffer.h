#pragma once
#include <vector>
#include <cstdint>
#include <stdexcept>
#include <iostream>

template <typename T>
class DataBuffer {
public:

    explicit DataBuffer(size_t capacity) : capacity_(capacity) {
        buffer_.reserve(capacity);
    }

    void push(const T& value) {
        if (buffer_.size() >= capacity_)
            throw std::overflow_error("DataBuffer full");
        buffer_.push_back(value);
    }

    void pushAll(const std::vector<T>& values) {
        for (const auto& v : values) push(v);
    }

    T pop() {
        if (buffer_.empty()) throw std::underflow_error("DataBuffer empty");
        T val = buffer_.front();
        buffer_.erase(buffer_.begin());
        return val;
    }

    std::vector<T> popAll() {
        std::vector<T> result = buffer_;
        buffer_.clear();
        return result;
    }

    bool   empty()    const { return buffer_.empty(); }
    size_t size()     const { return buffer_.size(); }
    size_t capacity() const { return capacity_; }

    friend std::ostream& operator<<(std::ostream& os, const DataBuffer<T>& db) {
        os << "DataBuffer[" << db.size() << "/" << db.capacity_ << "]: ";
        for (const auto& v : db.buffer_)
            os << std::hex << "0x" << static_cast<int>(v) << " ";
        return os << std::dec;
    }

private:
    size_t         capacity_;
    std::vector<T> buffer_;
};
