#ifndef _BIN2ARR_TEST_HPP_INCLUDED_
#define _BIN2ARR_TEST_HPP_INCLUDED_

#include "../bin2arr.hpp"
#define TESTCLASS _bin2arr_test
#include "testlib.hpp"

class _bin2arr_test : public _test {
protected:
  using _test::prt;
  string prt(VALUETYPE val);
  string prt(LANGUAGE val);
public:
  _bin2arr_test(const char *n) : _test(n) {};
  ~_bin2arr_test() {};
  using _test::expect;
  void expect(VALUETYPE val, VALUETYPE expected, const char *msg);
  void expect(LANGUAGE val, LANGUAGE expected, const char *msg);
};

#endif
