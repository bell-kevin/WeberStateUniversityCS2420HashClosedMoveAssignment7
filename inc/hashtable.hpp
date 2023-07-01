//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (7/2023)

#include <iostream>    // For input/output stream
#include <memory>      // For unique pointer tools
#include <functional>  // For the STL hash function
#include <string>     
#include <iomanip>     // Used for setting width in printTable()
#include <stdexcept>   // For throwing a std::logic_error
#include <cmath>       // For sqrt
#include <sstream>     // For stringstream. kevin bell added this line

using std::cout;
using std::cin;
using std::endl;
using std::unique_ptr;
using std::make_unique;
using std::hash;
using std::string;
using std::pair;
using std::logic_error;
using std::sqrt;

template <typename K, typename V>
class HashTable {
public:
  HashTable();                                                     // COPY FROM PRIOR ASSIGNMENT
  HashTable(const unsigned int customSlots);                       // COPY FROM PRIOR ASSIGNMENT
  HashTable(const HashTable<K, V>& obj) = delete;                  // Disabled - copy constructor
  HashTable<K, V>& operator=(const HashTable<K, V>& obj) = delete; // Disabled - copy assignment
  HashTable(HashTable<K, V>&& obj);                                // TODO
  HashTable<K, V>& operator=(HashTable<K, V>&& obj);               // TODO

  void create(const K& key, const V& value);                       // COPY FROM PRIOR ASSIGNMENT
  void create(const K& key, V&& value);                            // TODO
  V retrieve(const K& key) const;                                  // COPY FROM PRIOR ASSIGNMENT
  V& operator[](const K& key);                                     // COPY FROM PRIOR ASSIGNMENT
  bool exists(const K& key) const;                                 // COPY FROM PRIOR ASSIGNMENT
  void remove(const K& key);                                       // COPY FROM PRIOR ASSIGNMENT
  void resize();                                                   // kevin bell added this line*********

  void printTable() const;
  unsigned int getNumSlots() { return numSlots; }
  unsigned int getTotalCount() const;
  unsigned int getWorstCluster() const;

private:

  unique_ptr<pair<K, V>[]> keyValueArr;
  unique_ptr<int[]> statusArr;

  unsigned int hash(const K& key) const;
  unsigned int numSlots{ 20 };
  unsigned int numSlotsUsed{ 0 };
};


//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (7/2023)

// add my copied code here. this is the code from the prior assignment

template <typename K, typename V> 
unsigned int HashTable<K, V>::hash(const K& key) const { 
  return std::hash<K>{}(key) % numSlots; 
}

template <typename K, typename V>
HashTable<K, V>::HashTable() {
  keyValueArr = make_unique<pair<K, V>[]>(numSlots);
  statusArr = make_unique<int[]>(numSlots);

  for (unsigned int i = 0; i < numSlots; i++) {
    statusArr[i] = 0; // Set all status array elements to zero
  }
}

template <typename K, typename V>
HashTable<K, V>::HashTable(const unsigned int customSlots) : numSlots(customSlots) {
  keyValueArr = make_unique<pair<K, V>[]>(numSlots);
  statusArr = make_unique<int[]>(numSlots);

  for (unsigned int i = 0; i < numSlots; i++) {
    statusArr[i] = 0; // Set all status array elements to zero
  }
}

template <typename K, typename V>
void HashTable<K, V>::create(const K& key, const V& value) {
  unsigned int index = hash(key);

  while (statusArr[index] == 1) {
    index = (index + 1) % numSlots; // Linear probing to find an open slot
  }

  keyValueArr[index].first = key;
  keyValueArr[index].second = value;
  statusArr[index] = 1; // Mark the slot as used
  numSlotsUsed++;
  if (numSlotsUsed > numSlots / 2) {
    resize();
  }
}

template <typename K, typename V>
V HashTable<K, V>::retrieve(const K& key) const {
  unsigned int index = hash(key);

  while (statusArr[index] != 0) {
    if (statusArr[index] == 1 && keyValueArr[index].first == key) {
      return keyValueArr[index].second;
    }
    index = (index + 1) % numSlots; // Linear probing to search for the key
  }

  throw logic_error("Key not found in hash table.");
}

template <typename K, typename V>
V& HashTable<K, V>::operator[](const K& key) {
  unsigned int index = hash(key);

  while (statusArr[index] != 0) {
    if (statusArr[index] == 1 && keyValueArr[index].first == key) {
      return keyValueArr[index].second;
    }
    index = (index + 1) % numSlots; // Linear probing to search for the key
  }

  create(key, V{}); // Create a new key-value pair with a default-constructed value
  return keyValueArr[index].second;
}

template <typename K, typename V>
bool HashTable<K, V>::exists(const K& key) const {
  unsigned int index = hash(key);

  while (statusArr[index] != 0) {
    if (statusArr[index] == 1 && keyValueArr[index].first == key) {
      return true;
    }
    index = (index + 1) % numSlots; // Linear probing to search for the key
  }

  return false;
}

template <typename K, typename V>
void HashTable<K, V>::remove(const K& key) {
  unsigned int index = hash(key);

  while (statusArr[index] != 0) {
    if (statusArr[index] == 1 && keyValueArr[index].first == key) {
      statusArr[index] = -1; // Mark the slot as removed
      numSlotsUsed--;
      return;
    }
    index = (index + 1) % numSlots; // Linear probing to search for the key
  }
}

// new code below here

// Move Constructor
template <typename K, typename V>
HashTable<K, V>::HashTable(HashTable<K, V>&& obj)
    : numSlots(obj.numSlots), numSlotsUsed(obj.numSlotsUsed) {
  keyValueArr = std::move(obj.keyValueArr);
  statusArr = std::move(obj.statusArr);
  obj.numSlots = 0;
  obj.numSlotsUsed = 0;
}

// Move Assignment
template <typename K, typename V>
HashTable<K, V>& HashTable<K, V>::operator=(HashTable<K, V>&& obj) {
  if (this != &obj) {
    numSlots = obj.numSlots;
    numSlotsUsed = obj.numSlotsUsed;
    keyValueArr = std::move(obj.keyValueArr);
    statusArr = std::move(obj.statusArr);
    obj.numSlots = 0;
    obj.numSlotsUsed = 0;
  }
  return *this;
}

// R-value version of create
template <typename K, typename V>
void HashTable<K, V>::create(const K& key, V&& value) {
  unsigned int h = hash(key) % numSlots;
  unsigned int counter = 0;

  while (statusArr[h] == 1 && keyValueArr[h].first != key && counter < numSlots) {
    h = (h + 1) % numSlots;
    counter++;
  }

  if (statusArr[h] != 1) {
    statusArr[h] = 1;
    keyValueArr[h].first = key;
    keyValueArr[h].second = std::move(value);
    numSlotsUsed++;

    // Check if resizing is needed
    if (numSlotsUsed * 2 >= numSlots) { // i had to add this code
      resize(); // i had to add this code
    } // i had to add this code
  }
}

// Private method for resizing the hash table
template <typename K, typename V>
void HashTable<K, V>::resize() {
  unsigned int newNumSlots = numSlots * 2;
  HashTable<K, V> newHashTable(newNumSlots);

  for (unsigned int i = 0; i < numSlots; ++i) {
    if (statusArr[i] == 1) {
      newHashTable.create(keyValueArr[i].first, std::move(keyValueArr[i].second));
    }
  }

  *this = std::move(newHashTable);
}


//my new code ends here

template <typename K, typename V>
void HashTable<K, V>::printTable() const {
  for (unsigned int i = 0; i < numSlots; i++) {
    std::stringstream sstr;
    sstr << "[" << i << "]";
    cout << std::setw(12) << sstr.str() << " ";
  }
  cout << endl;
  for (unsigned int i = 0; i < numSlots; i++) {
    cout << std::setw(12) << keyValueArr[i].first << "|";
  }
  cout << endl;
  for (unsigned int i = 0; i < numSlots; i++) {
    cout << std::setw(12) << keyValueArr[i].second << "|";
  }
  cout << endl;
  for (unsigned int i = 0; i < numSlots; i++) {
    cout << std::setw(12) << statusArr[i] << "|";
  }
  cout << endl;
}


template <typename K, typename V>
unsigned int HashTable<K, V>::getTotalCount() const {
  unsigned int count = 0;
  for (unsigned int i = 0; i < numSlots; i++) {
    if (statusArr[i] == 1) {
      count++;
    }
  }
  return count;
}

template <typename K, typename V>
unsigned int HashTable<K, V>::getWorstCluster() const {
  unsigned int clusterCount = 0;
  unsigned int maxCluster = 0;
  for (unsigned int i = 0; i < numSlots; i++) {
    if (statusArr[i] == 1) {
      clusterCount++;
    }
    else {
      if (clusterCount > maxCluster) {
        maxCluster = clusterCount;
        clusterCount = 0;
      }
    }
  }
  if (clusterCount > maxCluster) {
    maxCluster = clusterCount;
  }
  return maxCluster;
}

