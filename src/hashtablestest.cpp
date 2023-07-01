//Copyright 2023, Bradley Peterson, Weber State University, All rights reserved. (7/2023)

#include "hashtable.hpp"
#include <string>

using std::string;
using std::stoi;

template <typename T>
bool checkTest(int testNum, int& correct, T whatItShouldBe, T whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {

    cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    //cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    //exit(1);
    return false;
  }
}

//This helps with testing, comment it in when ready, but do not modify the code.
bool checkTest(int testNum, int& correct, const string& whatItShouldBe, const string& whatItIs) {

  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {
    if (whatItShouldBe == "") {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been blank. " << endl;
    }
    else {
      cout << "***Failed test " << testNum << " *** " << endl << "   Output was " << whatItIs << endl << "   Output should have been " << whatItShouldBe << endl;
    }
    //cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    //exit(1);
    return false;
  }
}

template <typename T>
bool checkTestExistsKey(int testNum, int& correct, const T& key, bool whatItShouldBe, bool whatItIs) {
  if (whatItShouldBe == whatItIs) {
    correct++;
    cout << "Passed " << testNum << endl;
    return true;
  }
  else {

    if (whatItShouldBe) {
      cout << "***Failed test " << testNum << " *** " << endl << "This test should have found an item with key \"" << key << "\", This test did NOT find an item with key \"" << key << "\"" << endl;
    }
    else {
      cout << "***Failed test " << testNum << " *** " << endl << "This test should NOT have found an item with key \"" << key << "\", This test found an item with key \"" << key << "\"" << endl;
    }
    //cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    //exit(1);
    return false;
  }
}

bool checkTestCluster(int testNum, int& correct, unsigned int maxWhatItShouldBe, unsigned int whatItIs) {
  if (whatItIs <= maxWhatItShouldBe ) {
    correct++;
    cout << "Passed " << testNum << ". Your worst cluster was " << whatItIs << " items." << endl;
    return true;
  }
  else {

    cout << "***Failed " << testNum << " *** " << endl << " A cluster exists of " << whatItIs << " consecutive items, it shouldn't be worse than " << maxWhatItShouldBe << endl;

    //cout << "The unit test checker is closing down the program now due to a failed test" << endl;
    //exit(1);
    return false;
  }
}

//************************************************************
//A quick and simple class that simulates a Product object.
//************************************************************
class Product {
public:
  void setCost(int cost);
  void setName(const string&);
  string getName();
  int getCost();
  string getAllInfo();
private:
  string name;
  int cost{ 0 };
};
void Product::setCost(int cost) {
  this->cost = cost;
}
void Product::setName(const string& name) {
  this->name = name;
}
string Product::getName() {
  return name;
}
int Product::getCost() {
  return cost;
}
string Product::getAllInfo() {
  return "Name: " + name + ", Cost: " + std::to_string(cost);
}


//This helps with testing, do not modify.
bool testSimpleIntHash() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testSimpleIntHash Tests--------" << endl;

  cout << "|||### You need to comment in testSimpleIntHash() tests one-by-one###|||" << endl;

  // HashTable<string, string> myHash;

  // // Add "Monster Mash" into our hash with a key of 619238.  Try to retrieve it.
  // string myString = "Monster Mash";

  // myHash.create("619238", myString);

  // checkTest(testNum++, correct, "Monster Mash", myHash.retrieve("619238")); // 1

  // // Attempt to get the Monster Mash using the operator[] code.
  // checkTest(testNum++, correct, "Monster Mash", myHash["619238"]); // 2

  // // Attempt to change the value at this location:
  // myHash["619238"] = "Graveyard Smash";

  // checkTest(testNum++, correct, "Graveyard Smash", myHash["619238"]); // 3

  // // See if we can find it
  // checkTestExistsKey(testNum++, correct, "619238", true, myHash.exists("619238")); // 4

  // // See if we can find something that doesn't exist yet.
  // checkTestExistsKey(testNum++, correct, "1234", false, myHash.exists("1234")); // 5

  // // Removing it from the hash
  // myHash.remove("619238");
  // checkTestExistsKey(testNum++, correct, "619238", false, myHash.exists("619238")); // 6

  // // Add add in "The Monster Hash" values.  
  // myHash.create("13", "flash");
  // myHash.create("25", "vampires feast");
  // myHash.create("101", "humble abodes");
  // myHash.create("77", "Transylvania Twist");
  // myHash.create("12", "zombies");
  // myHash.create("42", "Wolfman");
  // myHash.create("97", "Dracula");
  // myHash.create("123", "Dracula's son");
  // myHash.create("500", "coffin-bangers");

  // // Attempt to retrieve some
  // checkTest(testNum++, correct, "zombies", myHash.retrieve("12")); // 7
  // checkTest(testNum++, correct, "Transylvania Twist", myHash.retrieve("77")); // 8
  // checkTest(testNum++, correct, "Dracula's son", myHash.retrieve("123")); // 9

  // // Now count up how many are in there
  // checkTest(testNum++, correct, 9u, myHash.getTotalCount()); // 10

  // // Now just verify that they aren't clustering up badly.
  // checkTestCluster(testNum++, correct, 7u, myHash.getWorstCluster()); // 11

  return (testNum - 1 == correct && correct > 0);
}

bool testHashOfObjects() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testHashOfObjects Tests--------" << endl;

  cout << "|||### You need to comment in testHashOfObjects() tests one-by-one###|||" << endl;

  // HashTable<string, Product> myHash;

  // // Add in a studentObject. Try to retrive it.
  // Product tempProduct;
  // tempProduct.setCost(5);
  // tempProduct.setName("Silly string");
  // myHash.create("12341-51231", tempProduct);
  // checkTest(testNum++, correct, "Silly string", myHash.retrieve("12341-51231").getName()); // 1

  // // Attempt to get the product using its ID code
  // checkTest(testNum++, correct, "Silly string", myHash["12341-51231"].getName()); // 2

  // // See what happens if two products have the same ID code. This should overwrite the former.
  // tempProduct.setCost(18);
  // tempProduct.setName("Novelty foam hat");
  // myHash["12341-51231"] = tempProduct;
  // checkTest(testNum++, correct, "Novelty foam hat", myHash["12341-51231"].getName()); // 3

  // // See if we can find it
  // checkTestExistsKey(testNum++, correct, "12341-51231", true, myHash.exists("12341-51231")); // 4

  // // See if we can find something that doesn't exist yet.
  // checkTestExistsKey(testNum++, correct, "56756-75675", false, myHash.exists("56756-75675")); // 5

  // // Remove it from the hash
  // myHash.remove("12341-51231");
  // checkTestExistsKey(testNum++, correct, "12341-51231", false, myHash.exists("12341-51231")); // 6

  return (testNum - 1 == correct && correct > 0);

}

bool testMove() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testMove Tests--------" << endl;

  cout << "|||### You need to comment in testMove() tests one-by-one###|||" << endl;
  // {
  //   HashTable<int, string> myHash;
  //   string stringToMove = "Invisible man";
  //   myHash.create(11111, std::move(stringToMove));
  //   checkTest(testNum++, correct, "", stringToMove); // 1
  //   checkTest(testNum++, correct, "Invisible man", myHash[11111]); // 2
  //   myHash.remove(11111);
  //   checkTest(testNum++, correct, 0u, myHash.getTotalCount()); // 3
  // }
  // {
  //   HashTable<int, string> myHash;
  //   string stringToMove = "The Creature from the Black Lagoon";
  //   myHash.create(11111, std::move(stringToMove));
  //   HashTable<int, string> moveIt(std::move(myHash));
  //   checkTest(testNum++, correct, 0u, myHash.getTotalCount()); // 4
  //   checkTest(testNum++, correct, "The Creature from the Black Lagoon", moveIt[11111]); // 5
  // }
  // {
  //   HashTable<int, string> myHash;
  //   string stringToMove = "The Bride of Frankenstein";
  //   myHash.create(11111, std::move(stringToMove));
  //   HashTable<int, string> moveIt = std::move(myHash);
  //   checkTest(testNum++, correct, 0u, myHash.getTotalCount()); // 6
  //   checkTest(testNum++, correct, "The Bride of Frankenstein", moveIt[11111]); // 7
  // }
  return (testNum - 1 == correct && correct > 0);

}


//This helps with testing, do not modify.
bool testHashofHashes() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testHashofHashes Tests--------" << endl;

  cout << "|||### You need to comment in testHashofHashes() tests one-by-one###|||" << endl;

  // HashTable<string, int> aliceAssignments;
  // aliceAssignments.create("1", 73);
  // aliceAssignments.create("2", 65);
  // aliceAssignments.create("4", 91);

  // HashTable<string, int> bobAssignments;
  // bobAssignments.create("1", 90);
  // bobAssignments.create("3", 84);
  // bobAssignments.create("4", 99);

  // HashTable<string, int> carlAssignments;
  // carlAssignments.create("1", 92);
  // carlAssignments.create("2", 92);
  // carlAssignments.create("3", 87);
  // carlAssignments.create("4", 10);

  // HashTable< string, HashTable<string, int> > studentAssignments;

  // studentAssignments.create("Alice", std::move(aliceAssignments));
  // studentAssignments.create("Bob",   std::move(bobAssignments));
  // studentAssignments.create("Carl",  std::move(carlAssignments));

  // //Ensure it went in
  // checkTest(testNum++, correct, 65, studentAssignments["Alice"]["2"]); // 1
  // checkTest(testNum++, correct, 84, studentAssignments["Bob"]["3"]); // 2
  // checkTest(testNum++, correct, 10, studentAssignments["Carl"]["4"]); // 3

  // //Now find the average of assignment 4 scores
  // int average = (studentAssignments["Alice"]["4"] + studentAssignments["Bob"]["4"] + studentAssignments["Carl"]["4"]) / 3;
  // checkTest(testNum++, correct, 66, average); // 4

  return (testNum - 1 == correct && correct > 0);

}

bool testRehashing() {

  int testNum = 1;
  int correct = 0;
  cout << "--------testRehashing Tests--------" << endl;

  cout << "|||### You need to comment in testRehashing() tests one-by-one###|||" << endl;

  // HashTable<int, string> myHash;

  // //Place in 10000 items.
  // int key = 0;
  // for (unsigned int i = 0; i < 10000; i++) {

  //   //this next part just helps create some variation in generated W#s...
  //   if (i % 2 == 0) {
  //     key += 17;
  //   }
  //   else if (i % 3 == 0) {
  //     key += 23;
  //   }
  //   else if (i % 5 == 0) {
  //     key += 51;
  //   }
  //   else if (i % 7 == 0) {
  //     key += 13;
  //   }
  //   else {
  //     key += 71;
  //   }
  //   string value = "a-" + std::to_string(i);
  //   myHash.create(key, value); //Just add a bunch of letter a's
  // }

  // //Make sure they all go in there. 
  // checkTest(testNum++, correct, 10000u, myHash.getTotalCount()); // 1

  // //Make sure the capacity is large enough
  // checkTest(testNum++, correct, 20480u, myHash.getNumSlots()); // 2

  // //Verify one of the values in the hash table.
  // checkTest(testNum++, correct, "a-2345", myHash.retrieve(76154)); // 3

  // checkTestCluster(testNum++, correct, 10000u, myHash.getWorstCluster()); // 4

  // //Remove the key "184275".
  // myHash.remove(184275);
  // checkTestExistsKey(testNum++, correct, 184275, false, myHash.exists(184275)); // 5

  // //There should be one less value now
  // checkTest(testNum++, correct, 9999u, myHash.getTotalCount()); // 6

  return (testNum - 1 == correct && correct > 0);

}

int main(int argc, char** argv) {

  int test = 0;
  int count = 0;

  if (argc > 1) {
    test = stoi(argv[1]);
  }
  switch (test) {
    case 0:
      if (testSimpleIntHash()) count++;
      if (testHashOfObjects()) count++;
      if (testMove()) count++;
      if (testHashofHashes()) count++;
      if (testRehashing()) count++;
      cout << "----------------" << endl;
      cout << "Passed " << count << " out of 5 group tests" << endl;
      cout << "--End of tests--" << endl;
      return count != 5;
    case 1:
      return !testSimpleIntHash();
    case 2:
      return !testHashOfObjects();
    case 3:
      return !testMove();
    case 4:
      return !testHashofHashes();
    case 5:
      return !testRehashing();
  }

}

