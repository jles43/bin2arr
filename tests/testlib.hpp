#ifndef _TEST_HPP_INCLUDED_
#define _TEST_HPP_INCLUDED_

#include <iostream>
#include <sstream>
#include <string>
#include <vector>
#include "string.h"

using namespace std;

#ifndef TESTCLASS
#define TESTCLASS _test
#endif

#define STARTTEST(name) { TESTCLASS _t(name)
#define ENDTEST _t.print(); }
#define EXPECT(val,xval,msg) _t.expect(val, xval, msg)

class _test {
protected:
  string m_name;
  vector<string> m_log;
  string prt(bool x);
  string prt(int x);
  string prt(string &s);
  void prts(string &buf, const char *toprint, int len);
  void failure(string value, string expected, const char *msg);
public:
  _test(const char *n) : m_name(n) {};
  ~_test() {};
  void expect(bool val, bool expected, const char *msg);
  void expect(int val, int expected, const char *msg);
  void expect(const char *val, const char *expected, const char *msg);
  void expect(string &val, const char *expected, const char *msg);
  void print(void);
};

#endif
