#ifndef LAB3_SERIALIZABLE_H
#define LAB3_SERIALIZABLE_H

#include <string>

using namespace std;

class ISerializable {
public:
  virtual ~ISerializable() = default;

  virtual bool serialize(const string& filename) const = 0;
  virtual bool deserialize(const string& filename) = 0;
};

#endif
