#pragma once

template<typename T>
class UniquePtr {
    T* data;

public:

    UniquePtr() : data(nullptr) {};

    UniquePtr(T* data) : data(data) {};

    UniquePtr(const UniquePtr<T>& other) = delete;
    UniquePtr& operator=(const UniquePtr<T>& other) = delete;

    UniquePtr(UniquePtr<T>&& other) {
        data = other.data;
        other.data = nullptr;
    }

    UniquePtr& operator=(UniquePtr<T>&& other) {
        if (this != &other) {
            delete data;

            data = other.data;
            other.data = nullptr;
        }
        return *this;
    }

    ~UniquePtr() noexcept {
        delete data;
    }

    T& operator*() const noexcept {
        return *data;
    }

    T* operator->() const noexcept {
        return data;
    }

    void reset(T* newData = nullptr) {
        if (data != newData) {
            delete data;
            data = newData;
        }
    }

    T* release() noexcept {
        T* temp = data;
        data = nullptr;
        return temp;
    }

    explicit operator bool() const noexcept {
        return data != nullptr;
    }

    bool operator==(std::nullptr_t) const noexcept {
        return data == nullptr;
    }

    bool operator!=(std::nullptr_t) const noexcept {
        return data != nullptr;
    }

    bool operator==(const UniquePtr<T>& other) const noexcept {
        return data == other.data;
    }

    bool operator!=(const UniquePtr<T>& other) const noexcept {
        return data != other.data;
    }

    T* get() const noexcept {
        return data;
    }
};
