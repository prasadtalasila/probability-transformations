#ifndef PT_ITERATOR_H_
#define PT_ITERATOR_H_

namespace pt {
template<typename T>
class iterator_if {
  public:
    //start the internal iterator
    virtual void begin() = 0;

    //check whether there is a next element to iterate on.
    //returns true if there is a next element
    //  false if the iterator has reached the end
    virtual bool has_next() = 0;

    //fetch the next element. If this method is called after
    //reaching the end of the iterator, it returns nullptr object
    virtual T next() = 0;
};
}

#endif