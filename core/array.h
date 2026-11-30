#ifndef LAB3_ARRAY_H
#define LAB3_ARRAY_H

#include <string>

using std::string;

class Array {
private:
  bool isValidIndex(int index) const;
  void insertAt(int index, const string& value);

  string* data;
  int size;

public:
  Array();
  Array(const Array& other);
  Array& operator=(const Array& other);
  ~Array();

  void pushIndex(int index, const string& value);
  void pushBack(const string& value);
  string get(int index) const;
  void remove(int index);
  void replace(int index, const string& value);
  int length() const;
  void print() const;
};

#endif
