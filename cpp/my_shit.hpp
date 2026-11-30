#include <functional>
#include <ostream>

namespace my_shit {
template <typename T> class vector {
  int _capacity;
  int _size;
  T *buffer;

public:
  vector() {
    _capacity = 5;
    _size = 0;
    buffer = new T[_capacity];
  }

  void push_back(T item) {
    if (_size == _capacity) {
      _capacity *= 2;
      T *new_buffer = new T[_capacity];
      std::copy_n(buffer, _size, new_buffer);
      delete[] buffer;
      buffer = new_buffer;
    }
    buffer[_size] = item;
    _size++;
  }

  void pop_back() {
    // TODO: free any memory as needed.
    if (_size <= 0)
      return;
    _size--;
  }

  int size() const { return _size; }

  T &operator[](std::size_t i) { return buffer[i]; }
  // needed for const vectors such as in my print overload fn.
  const T &operator[](std::size_t i) const { return buffer[i]; }

  ~vector() { 
    // TODO: Also free all objects!!
    delete[] buffer; 
  }
};

template <typename T>
std::ostream &operator<<(std::ostream &out, const vector<T> &vec) {
  out << '[';
  for (int i = 0; i < vec.size(); i++) {
    if (i != 0)
      out << ", ";
    out << vec[i];
  }
  out << ']';
  return out;
}


template <typename Key, typename Value>
class unordered_map {
  int num_buckets = 10;
  int _size;
  vector<std::pair<Key, Value>>* buckets = new vector<std::pair<Key, Value>>[num_buckets];
  std::hash<Key> hasher;

public:
  unordered_map() {
  }

  Value& operator[](Key key) { 
    // we have to assign an empty value to this key, and return a mutable ref.
    int bucket_i = hasher(key) % num_buckets;
    Value& val = Value{};
    buckets[bucket_i].push_back(std::pair<Key, Value>{key, val});
    return val;
  }

  ~unordered_map() {
    delete[] buckets;
  }
};


} // namespace my_shit
