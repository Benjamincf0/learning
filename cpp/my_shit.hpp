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

  ~vector() { delete[] buffer; }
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

} // namespace my_shit
