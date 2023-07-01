# 


== We're Using GitHub Under Protest ==

This project is currently hosted on GitHub.  This is not ideal; GitHub is a
proprietary, trade-secret system that is not Free and Open Souce Software
(FOSS).  We are deeply concerned about using a proprietary system like GitHub
to develop our FOSS project. I have a [website](https://bellKevin.me) where the
project contributors are actively discussing how we can move away from GitHub
in the long term.  We urge you to read about the [Give up GitHub](https://GiveUpGitHub.org) campaign 
from [the Software Freedom Conservancy](https://sfconservancy.org) to understand some of the reasons why GitHub is not 
a good place to host FOSS projects.

If you are a contributor who personally has already quit using GitHub, please
email me at **bellKevin@pm.me** for how to send us contributions without
using GitHub directly.

Any use of this project's code by GitHub Copilot, past or present, is done
without our permission.  We do not consent to GitHub's use of this project's
code in Copilot.

![Logo of the GiveUpGitHub campaign](https://sfconservancy.org/img/GiveUpGitHub.png)

# begin prompt

Closed Hashing with Move Semantics. implement an array-based hash table. the key data type and
the value data type will be a template. Your responsibility is to support: Move semantics, with a move constructor, a move assignment, and a create method for R-values. And a hash table resizing operation that uses move semantics.
Class Overview: The HashTable class is as follows:
//******************
//The HashTable class
//******************
template <typename K, typename V>
class HashTable {
public:
HashTable();
// COPY FROM PRIOR ASSIGNMENT
HashTable(const unsigned int customSlots);
// COPY FROM PRIOR ASSIGNMENT
HashTable(const HashTable<K, V>& obj) = delete;
// Disabled - copy constructor
HashTable<K, V>& operator=(const HashTable<K, V>& obj) = delete; // Disabled - copy assignment
HashTable(HashTable<K, V>&& obj);
// TODO
HashTable<K, V>& operator=(HashTable<K, V>&& obj);
// TODO
void create(const K& key, const V& value);
void create(const K& key, V&& value);
V retrieve(const K& key) const;
V& operator[](const K& key);
bool exists(const K& key) const;
void remove(const K& key);
// COPY FROM PRIOR ASSIGNMENT
// TODO
// COPY FROM PRIOR ASSIGNMENT
// COPY FROM PRIOR ASSIGNMENT
// COPY FROM PRIOR ASSIGNMENT
// COPY FROM PRIOR ASSIGNMENT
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
The public members are as follows:
The create() method – R Value: Similar in many ways to the L-value version, with one important distinction. Instead of copying the value to
the keyValueArr using the assignment operator =, instead move the value. To do that, turn the value
parameter into an R-value using std::move().•
The move constructor: Copy the integer data members from the parameter object into the “this” object.
Set the parameter object’s data members to zero. Move the two arrays from the parameter object to the
“this” object. For example, the status array is moved with just:
this->statusArr = std::move(obj.statusArr);
A unique pointer knows how to handle its own move semantics, and so obj.statusArr will be nulled out once
the move is complete.
•The move assignment(operator=): Similar to the move constructor, with two differences. One is to check
if the “this” object and the parameter object are the same object. If they are different objects, proceed with
the move logic as found in the move constructor. At the end of this method, return *this;
•Resizing logic:
The last part of this project attempts to resize the hash table by supplying more data than there are slots.
Only the L-value version of create() needs to be modified for resizing. The R-value version could be
modified for resizing, but no test code covers this scenario.
In the L-value create() method, check if adding one more slot will make the number of slots to be used will
hit a 50% threshold compared to the number of slots. Be very careful implementing this arithmetic as
integer division may not give the desired result.
When a resize logic is detected, then inside that if statement, perform the following steps:
o Create a new HashTable object, and use the overloaded constructor size it to double the current
number of slots. (At this point the code will have two hash table objects, the “this” and the new hash
table object just created. The goal is to copy everything in the “this” into the new object.)
o Loop with numSlots iterations.
o Check if the status array at this iteration is a 1. If so, the “this” hash table has a used slot here
and it must be moved to the new hash table object….
o Call the new hash table object’s R-value create method. Pass in the key (no need to move the
key). For the second value, pass in the value, and have this entire value wrapped in
std::move(), so that the value is an R-value and can be moved.
o Outside the for loop, move the new hash table object into this with
*this = std::move(new hash table object);
That will trigger the operator= move assignment written earlier. When complete, the new hash table
object will be emptied oput and the “this” object will be resized.
Close the if statement from the resize logic. Let the rest of the create() code continue as it was prior to
adding in rsize() logic: inserting the key/value pair passed into this create() call.
