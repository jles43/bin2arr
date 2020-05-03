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
#define EXPECT_NULL(val,msg) _t.expectnullptr((void *)val, true, msg)
#define EXPECT_NOTNULL(val,msg) _t.expectnullptr((void *)val, false, msg)
#define EXPECT_STRINGS(val,xval,msg) _t.expect(val, xval, msg)

class _test {
protected:
  string m_name;
  vector<string> m_log;
  string prt(bool x);
  string prt(int x);
  string prt(const char *s);
  string prt(string &s);
  string prt(void *p);
  void prts(string &buf, const char *toprint, int len);
  void failure(string value, string expected, const char *msg);
  void failure(int pos, string value, string expected, const char *msg);
public:
  _test(const char *n) : m_name(n) {};
  ~_test() {};
  void expect(bool val, bool expected, const char *msg);
  void expect(int val, int expected, const char *msg);
  void expect(const char *val, const char *expected, const char *msg);
  void expect(string &val, const char *expected, const char *msg);
  void expect(vector<string> &val, const char *expected[], const char *msg);
  void expectnullptr(void *ptr, bool eq, const char *msg);
  void print(void);
};

#endif
