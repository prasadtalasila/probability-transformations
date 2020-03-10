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
      //the frequency is stored in the second parameter of the method
      // and the method returns true status.
      //false will be returned for a non-existing element in which case
      //the value of frequency is undefined 
      virtual bool get(std::string hash_string, double& frequency) = 0;

      //get the data corresponding to an element from the storage.
      //the data is stored in the second parameter of the method
      // and the method returns true status.
      //false will be returned for a non-existing element in which case
      //the contents of data are undefined 
      virtual bool get(std::string hash_string, 
        std::vector<uint8_t>& data) = 0;

      //get all the keys as a vector. We can use the vector
      //to iterate over the storage elements. This method is 
      //most useful for small storage use cases. For large,
      //use cases, it is better to use the iterator methods.
      virtual std::vector<std::string> keys() = 0;

      //store an element
      //if an element already exists, it's frequency is incremented
      //by the count parameter.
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
        put(std::vector<uint8_t>& data, double count = 1) = 0;

      //increment the frequency of an existing data block.
      //Returns: true if the hash_string is found in the base_table.
      //  the corresponding count is incremented.
      //
      //This method call will return false if the storage
      //stores the data blocks and the hash_string is no found.
      virtual bool put(std::string hash_string, double count = 1) = 0;

      //remove a data block from the storage. The method returns true
      //if the element exists in the storage with the frequency that is 
      //more than the specified count.
      //Otherwise, it returns false.
      //When the becomes zero, the data block is removed from the storage.
      virtual bool remove(std::string hash_string, double count = 1) = 0;

      //returns the number of elements in the storage container
      virtual double size() = 0;

      //Tells the option for storage of data blocks
      //Returns: true if the blocks are being stored
      //    false otherwise
      virtual bool blocks_stored() = 0;
  };
}

#endif
