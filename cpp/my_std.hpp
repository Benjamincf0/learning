#include <cstddef>
#include <functional>
#include <memory>
#include <ostream>

namespace my_std {
template <typename T> class vector {
  int _capacity;
  int _size;
  T *buffer;

public:
  vector() {
    _capacity = 5;
    _size = 0;
    buffer = static_cast<T*>(::operator new(_capacity*sizeof(T)));
  }

  // copy constructor
  vector(const vector& other)
    : _capacity(other._capacity), _size(other._size),
      buffer(static_cast<T*>(::operator new(_capacity*sizeof(T)))){
      std::uninitialized_copy_n(other.buffer, _size, buffer);
  };

  // move constructor
  vector(vector&& other)
    : _capacity(other._capacity), _size(other.size), buffer(other.buffer) {
      other._capacity = other._size = 0;
      other.buffer = nullptr;
  };

  void push_back(T item) {
    if (_size == _capacity) {
      _capacity *= 2;
      T* new_buffer = static_cast<T*>(::operator new(_capacity*sizeof(T)));
      std::uninitialized_move_n(buffer, _size, new_buffer);
      std::destroy_n(buffer, _size);
      ::operator delete(buffer);
      buffer = new_buffer;
    }
    new (buffer+_size) T(std::move(item)); // placement new
    _size++;
  }

  void pop_back() {
    if (_size <= 0)
      return;
    _size--;
    (buffer+_size)->~T();
  }


  int size() const { return _size; }

  T &operator[](std::size_t i) { return buffer[i]; }
  // needed for const vectors such as in my print overload fn.
  const T &operator[](std::size_t i) const { return buffer[i]; }

  ~vector() { 
    std::destroy_n(buffer, _size);
    ::operator delete(buffer);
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
  int _size = 0;
  vector<std::pair<Key, Value>>* buckets = new vector<std::pair<Key, Value>>[num_buckets];
  std::hash<Key> hasher;

public:
  unordered_map() {
  }

  Value& operator[](Key key) { 
    // we have to assign an empty value to this key, and return a mutable ref.
    int bucket_i = hasher(key) % num_buckets;


    auto& bucket = buckets[bucket_i];
    std::pair<Key, Value>* item = nullptr;
    for (int i = 0; i < bucket.size(); i++) {
      if (key == bucket[i].first) {
        item = &bucket[i];
        break;
      }
    }

    if(item == nullptr) {
      bucket.push_back({key, Value{}});
      item = &bucket[bucket.size() - 1];
      _size++;
    }
    return item->second;
  }

  ~unordered_map() {
    delete[] buckets;
  }
};


template<typename Key, typename Value>
std::ostream &operator<<(std::ostream &out, unordered_map<Key,Value> &map) {
  out << '{';
  for (Key k : map.getKeys()) {
    out << ", " << k << " : " << map[k];
  }
  out << '}';
  return out;
}

} // namespace my_std
