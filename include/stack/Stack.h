#ifndef STACK_H
#define STACK_H

#include <vector>
#include <stdexcept>

// Template class — T can be int, float, string, etc.
template<typename T>
class Stack {
    std::vector<T> data;
public:
    void push(T v);
    void pop();
    T    top() const;
    bool isEmpty() const;
    int  size() const;
};

// ─── Template implementations must live in the header ───

template<typename T>
void Stack<T>::push(T v) {
    data.push_back(v);
}

template<typename T>
void Stack<T>::pop() {
    if (data.empty())
        throw std::runtime_error("Stack underflow");
    data.pop_back();
}

template<typename T>
T Stack<T>::top() const {
    if (data.empty())
        throw std::runtime_error("Stack empty");
    return data.back();
}

template<typename T>
bool Stack<T>::isEmpty() const {
    return data.empty();
}

template<typename T>
int Stack<T>::size() const {
    return static_cast<int>(data.size()); // ✔ static_cast fixed
}

#endif