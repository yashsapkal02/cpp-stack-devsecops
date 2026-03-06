// Stack.cpp
// Explicit Template Instantiation
// This tells the compiler to pre-compile Stack<T> for these specific types.
// This reduces compile time in larger projects by avoiding
// re-instantiation in every translation unit that includes Stack.h

#include "stack/Stack.h"
#include <string>

// Pre-instantiate Stack for commonly used types
template class Stack<int>;
template class Stack<float>;
template class Stack<double>;
template class Stack<std::string>;