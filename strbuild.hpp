// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#ifndef _STRBUILD_HPP_INCLUDED_
#define _STRBUILD_HPP_INCLUDED_

#include <string>

using namespace std;

#ifdef __TEST__
#define private public
#endif

class strbuilder {
private:
  string m_str;
public:
  strbuilder() : m_str("") {};
  strbuilder(string &s) : m_str(s) {};
  strbuilder(const char *s) : m_str(s) {};
  void reset(void) {m_str="";};
  string &str(void) {return m_str;};
  const char *chars(void) {return m_str.c_str();};
  strbuilder& operator << (char x) {m_str+=x; return *this;};
  strbuilder& operator << (int x);
  strbuilder& operator << (const char *x) {m_str+=x; return *this;};
  strbuilder& operator << (string &x) {m_str+=x; return *this;};
};

#endif
