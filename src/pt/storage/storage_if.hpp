#ifndef PT_STORAGE_IF_H_
#define PT_STORAGE_IF_H_

#include "pt/iterator_if.hpp"

#include <cstdint>
#include <string>
#include <tuple>
#include <vector>

namespace pt {
  //a dictionary compatible interface
  //depending on the performance requirements, this interface
  //can either be implemented as map or unordered_map.
  //
  //this interface has the requirement of thread-safety.
  //all the classes that implement this interface must ensure
  //thread-safety on all the methods given here.
  class storage_if : public pt::iterator_if<std::string> {
    public:
      //get an frequency of an element from the storage.
      //the frequency is stored in the second parameter of the method.
      //false will be returned for a non-existing element
      //the value of frequency is undefined 
      //when the return status is false.
      //this method expects hash_string as input parameter.
      virtual bool get(std::string hash_string, double& frequency) = 0;

      //get the data corresponding to an element from the storage.
      //the data is stored in the second parameter of the method.
      //false will be returned for a non-existing element
      //the contents of data are undefined 
      //when the return status is false.
      //this method expects hash_string as input parameter.
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& data) = 0;

      //get all the keys as a vector. We can use the vector
      //to iterate over the storage elements.
      virtual std::vector<std::string> keys() = 0;

      //store an element
      //if an element already exists, it's frequency (count) is incremented.
      //the return value is a pair of <status, hash_string>
      //status is:
      //true - when the insertion of element is successful. This success can 
      //  come in two ways. One is the successful insertion of a new element.
      //  other is the successful increment of the frequency of an existing 
      //  element.
      //false - otherwise, this is true even for the case when the frequency
      //  is incremented
      //hash_string is:
      // is the hash_string of the block put into the storage now.
      //hash_string is only valid if the status is true.
      virtual std::pair<bool, std::string> 
        put(std::vector<uint8_t>& data) = 0;

      //remove a data block from the storage. The method returns true
      //if the element exists in the storage. Otherwise, it returns
      //false.
      //If the data referenced by the string exists in memory, it's
      //reference count is decremented by one. When the reference
      //count reaches zero, the data block is removed from the storage.
      virtual bool remove(std::string hash_string) = 0;

      //returns the number of elements in the storage container
      virtual double size() = 0;
  };
}

#endif
