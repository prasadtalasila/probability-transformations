#ifndef PT_STORAGE_IF_H
#define PT_STORAGE_IF_H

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
  class storage_if {
    public:
      //get an frequency of an element from the storage.
      //the frequency is stored in the second parameter of the method.
      //false will be returned for a non-existing element
      //the value of frequency is undefined 
      //when the return status is false.
      //this method expects hash_string as input parameter.
      virtual bool get(std::string hash_string, double& frequency) = 0;

      //get the chunk corresponding to an element from the storage.
      //the chunk is stored in the second parameter of the method.
      //false will be returned for a non-existing element
      //the contents of chunk are undefined 
      //when the return status is false.
      //this method expects hash_string as input parameter.
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& chunk) = 0;

      //store an element
      //if an element already exists, it's frequency (count) is incremented.
      //the return status is:
      //true - when a new element is inserted
      //false - otherwise, this is true even for the case when the frequency
      //  is incremented
      virtual bool put(std::vector<uint8_t>& chunk) = 0;

      //remove a chunk from the storage. The method returns true
      //if the element exists in the storage. Otherwise, it returns
      //false.
      //If the chunk referenced by the string exists in memory, it's
      //reference count is decremented by one. When the reference
      //count reaches zero, the chunk is removed from the storage.
      virtual bool remove(std::string hash_string) = 0;

      //returns the number of elements in the storage container
      virtual double size() = 0;
  };
}

#endif
