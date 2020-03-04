#ifndef TEST_PT_MOCK_ITERATOR_H_
#define TEST_PT_MOCK_ITERATOR_H_

#include "pt/iterator_if.hpp"

#include <gmock/gmock.h>

#include<iostream>

namespace test {

template<typename T>
class mock_iterator : public pt::iterator_if<T> {
  public:
    mock_iterator() { };
    ~mock_iterator() { };
    MOCK_METHOD(void, begin, (), (override));
    MOCK_METHOD(bool, has_next, (), (override));
    MOCK_METHOD(T, next, (), (override));
};

}
#endif