#ifndef LAB3_HASH_TABLE_H
#define LAB3_HASH_TABLE_H

#include <string>
#include "serializable.h"

using namespace std;

class IHashTable : public ISerializable {
public:
  virtual ~IHashTable() = default;
  virtual bool add(string key, string value) = 0;
  virtual string get(string key) const = 0;
  virtual bool contains(const string& key) const = 0;
  virtual bool remove(const string& key) = 0;
};

#endif
