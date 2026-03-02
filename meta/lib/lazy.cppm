module;
#include <cstddef>
#include <functional>
#include <iostream>
#include <string_view>
#include <utility>

export module meta:lazy;

export template <typename T> class LazyBox {
public:
    using computor_function = std::function<T()>;

private:
    computor_function computor_;
    bool computed_;
    union {
        T value_;
    };

public:
    LazyBox(computor_function computor);
    LazyBox(const T& value);
    LazyBox(T&& value);
    template <typename... E> LazyBox(E... args);
    LazyBox(const LazyBox& rhs);
    ~LazyBox();

    [[nodiscard]] T& get();
};

template <typename T> LazyBox<T>::LazyBox(computor_function computor) : computor_{ computor }, computed_{} {}

template <typename T> LazyBox<T>::LazyBox(const T& value) : computed_{ true }, value_{ value } {}

template <typename T> LazyBox<T>::LazyBox(const LazyBox& rhs) : computed_{ rhs.computed_ } {
    if (computed_) {
        new(&value_) T{ rhs.value_ };
    }
    else {
        computor_ = rhs.computor_;
    }
}

template <typename T> LazyBox<T>::LazyBox(T&& value) : computed_{ true }, value_{ std::move(value) } {}

template <typename T>
template <typename... E>
LazyBox<T>::LazyBox(E... args) : computor_{ [=]() { return T{args...}; } }, computed_{} {}

template <typename T> T& LazyBox<T>::get() {
    if (!computed_) {
        new (&value_) T{ computor_() }; // no copy
        computed_ = true;
    }
    return value_;
}
template <typename T> LazyBox<T>::~LazyBox() {
    if (computed_) {
        value_.~T();
    }
}

export template <typename T> class LazyVectorIterator {
private:
    LazyBox<T>* lazy_;

public:
    LazyVectorIterator();
    LazyVectorIterator(LazyBox<T>* ptr);

    T& operator*();
};
template <typename T> LazyVectorIterator<T>::LazyVectorIterator() : lazy_{} {}
template <typename T> LazyVectorIterator<T>::LazyVectorIterator(LazyBox<T>* ptr) : lazy_{ ptr } {}

template <typename T> T& LazyVectorIterator<T>::operator*() { return lazy_->get(); }

export template <typename T> class LazyVector {
    std::vector<LazyBox<T>> vector_;

public:
    LazyVector() = default;
    LazyVector(const LazyVector& v);
    LazyVector(LazyVector&& v);
    T& operator[](std::size_t n);
    const T& operator[](std::size_t n) const;

    void push_back(T val);
    void push_back(LazyBox<T>::computor_function computor);
    template <typename... Args> void emplace_back(Args &&...args) { vector_.emplace_back(std::forward<Args>(args)...); }
    T& back();
};
template <typename T> LazyVector<T>::LazyVector(const LazyVector& v) : vector_{ v } {}
template <typename T> LazyVector<T>::LazyVector(LazyVector&& v) : vector_{ std::move(v) } {}
template <typename T> T& LazyVector<T>::operator[](std::size_t n) { return vector_[n].get(); }
template <typename T> const T& LazyVector<T>::operator[](std::size_t n) const { return vector_[n].get(); }

template <typename T> void LazyVector<T>::push_back(T val) { vector_.emplace_back(val); }
template <typename T> void LazyVector<T>::push_back(LazyBox<T>::computor_function computor) {
    vector_.emplace_back(computor);
}

template <typename T> T& LazyVector<T>::back() { return vector_.back().get(); }

