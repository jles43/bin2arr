// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#ifndef _BIN2ARR_TEST_HPP_INCLUDED_
#define _BIN2ARR_TEST_HPP_INCLUDED_

#include "../bin2arr.hpp"
#define TESTCLASS _bin2arr_test
#include "testlib.hpp"

class _bin2arr_test : public _test {
protected:
  #ifdef __WATCOMC__
  USING_TEST_PRT
  /*string prt(bool x) {return _test::prt(x);};
  string prt(int x) {return _test::prt(x);};
  string prt(const char *s) {return _test::prt(s);};
  string prt(string &s) {return _test::prt(s);};
  string prt(void *p) {return _test::prt(p);};*/
  #else
  using _test::prt;
  #endif
  string prt(VALUETYPE val);
  string prt(LANGUAGE val);
public:
  _bin2arr_test(const char *n) : _test(n) {};
  ~_bin2arr_test() {};
  #ifdef __WATCOMC__
  /*void expect(bool val, bool expected, const char *msg) {_test::expect(val,expected,msg);};
  void expect(int val, int expected, const char *msg) {_test::expect(val,expected,msg);};
  void expect(const char *val, const char *expected, const char *msg) {_test::expect(val,expected,msg);};
  void expect(string &val, const char *expected, const char *msg) {_test::expect(val,expected,msg);};
  void expect(vector<string> &val, const char *expected[], const char *msg) {_test::expect(val,expected,msg);};*/
  USING_TEST_EXPECT
  #else
  using _test::expect;
  #endif
  void expect(VALUETYPE val, VALUETYPE expected, const char *msg);
  void expect(LANGUAGE val, LANGUAGE expected, const char *msg);
};

#endif
