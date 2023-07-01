//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (7/2023)

#include <iostream>    // For input/output stream
#include <memory>      // For unique pointer tools
#include <functional>  // For the STL hash function
#include <string>     
#include <iomanip>     // Used for setting width in printTable()
#include <stdexcept>   // For throwing a std::logic_error
#include <cmath>       // For sqrt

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

