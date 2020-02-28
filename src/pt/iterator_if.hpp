#ifndef PT_ITERATOR_H_
#define PT_ITERATOR_H_

template<typename T>
class iterator_if {
  public:
    virtual bool has_next() = 0;
    virtual T next() = 0;
};

#endif