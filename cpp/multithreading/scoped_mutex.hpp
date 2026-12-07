namespace my_std {

template <typename M> class lock_guard {
  M &_m;

public:
  lock_guard(M &m) : _m(m) { _m.lock(); }

  ~lock_guard() { _m.unlock(); }

  // delete copy constructor
  lock_guard(const lock_guard &) = delete;

  // delete copy assignment operator
  lock_guard &operator=(const lock_guard &) = delete;
};
} // namespace my_std
