#include "array.h"

#include <iostream>
#include <stdexcept>
#include <utility>

using namespace std;

Array::Array() : data(nullptr), size(0) {}

Array::Array(const Array& other) : data(nullptr), size(other.size) {
  if (size == 0) return;

  string* newData = new string[size];
  try {
    for (int i = 0; i < size; ++i) {
      newData[i] = other.data[i];
    }
  } catch (...) {
    delete[] newData;
    throw;
  }

  data = newData;
}

Array& Array::operator=(const Array& other) {
  if (this == &other) return *this;

  Array copy(other);
  swap(data, copy.data);
  swap(size, copy.size);

  return *this;
}

Array::~Array() {
  delete[] data;
}

bool Array::isValidIndex(int index) const {
  return index >= 0 && index < size;
}

void Array::insertAt(int index, const string& value) {
  size_t newSize = size;
  ++newSize;
  int nextSize = newSize;

  if (nextSize <= size) throw length_error("Array is too large");

  string* newData = new string[newSize];
  try {
    for (int i = 0; i < index; ++i) {
      newData[i] = data[i];
    }

    newData[index] = value;

    for (int i = index; i < size; ++i) {
      newData[i + 1] = data[i];
    }
  } catch (...) {
    delete[] newData;
    throw;
  }

  delete[] data;
  data = newData;
  size = nextSize;
}

void Array::pushIndex(int index, const string& value) {
  if (isValidIndex(index)) insertAt(index, value);
}

void Array::pushBack(const string& value) {
  insertAt(size, value);
}

string Array::get(int index) const {
  if (!isValidIndex(index)) return {};

  return data[index];
}

void Array::remove(int index) {
  if (!isValidIndex(index)) return;

  if (size == 1) {
    delete[] data;
    data = nullptr;
    size = 0;

    return;
  }

  string* newData = new string[size - 1];
  try {
    for (int i = 0; i < index; ++i) {
      newData[i] = data[i];
    }

    for (int i = index + 1; i < size; ++i) {
      newData[i - 1] = data[i];
    }
  } catch (...) {
    delete[] newData;
    throw;
  }

  delete[] data;
  data = newData;
  --size;
}

void Array::replace(int index, const string& value) {
  if (isValidIndex(index)) data[index] = value;
}

int Array::length() const {
  return size;
}

string Array::toString() const {
  string result;

  for (int i = 0; i < size; ++i) {
    result += data[i] + ' ';
  }

  return result + '\n';
}

void Array::print() const {
  cout << toString();
}
