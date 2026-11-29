// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "testlib.hpp"
#include <strbuild.hpp>

#include <stdio.h>

#ifdef __WATCOMC__

ostream& operator << (ostream& os, string s)
{
  os << s.c_str();
  return os;
}

static string to_string(int x)
{
  char buf[32];
  snprintf(buf, 31, "%d", x);
  string s(buf);
  return s;
}
#endif

const char *prtc(char c)
{
  static char buf[5];
  static char hex[]="0123456789abcdef";
  static char esc[]   ="\'\"\\\n\t\v\b\r\f";
  static char escout[]="\'\"\\ntvbrf";
  int i = 0;
  char *cp;
  if ((cp=strchr(esc, c))!=nullptr) {
    int idx=cp-esc;
    buf[i++]='\\';
    buf[i++]=escout[idx];
  }
  else if ((unsigned char)c>0x80 || c<' ') {
    buf[i++]='\\';
    buf[i++]='x';
    buf[i++]=hex[(c>>4)&15];
    buf[i++]=hex[c&15];
  }
  else
    buf[i++]=c;
  buf[i]='\0';
  return buf;
}

string _test::prt(bool v)
{
  if (v)
    return string("true");
  else
    return string("false");
}

string _test::prt(int v)
{
  return to_string(v);
}

void _test::prts(string &outs, const char *s, int len)
{
  for (int i=0; i<len; i++)
    outs += prtc(s[i]);
}

string _test::prt(string &s)
{
  string res("\"");
  prts(res, s.c_str(), s.length());
  res += "\"";
  return res;
}

string _test::prt(const char *ps)
{
  string s(ps);
  return prt(s);
}

string _test::prt(void *p)
{
  if (p==nullptr) return string("nullptr");
  char buf[32];
  snprintf(buf, 31, "%p", p);
  return string(buf);
}

void _test::failure(string v, string x, const char *msg)
{
  strbuilder sb;
  sb << msg << ": got " << v << ", expected " << x;
  m_log.push_back(sb.str());
}

void _test::failure(int pos, string v, string x, const char *msg)
{
  strbuilder sb;
  sb << msg << ": mismatch at " << pos << ": got " << v << ", expected " << x;
  m_log.push_back(sb.str());
}

void _test::expect(bool v, bool x, const char *msg)
{
  if (v!=x) 
    failure(prt(v), prt(x), msg);
}

void _test::expect(int v, int x, const char *msg)
{
  if (v!=x)
    failure(prt(v), prt(x), msg);
}

void _test::expect(const char *v, const char *x, const char *msg)
{
  string sv, sx;
  if (x==nullptr && v!=nullptr) {
    sv=v;
    failure(prt(sv), string("nullptr"), msg);
  } else if (x!=nullptr && v==nullptr) {
    sx=x;
    failure(string("nullptr"), prt(sx), msg);
  } else if (x!=nullptr && v!=nullptr) {
    sv=v;
    sx=x;
    if (sv!=sx)
      failure(prt(sv), prt(sx), msg);
  } // else x==nullptr && v==nullptr ==> OK
}

void _test::expect(string &v, const char *x, const char *msg)
{
  string sx(x);
  if (v!=sx)
    failure(prt(v), prt(sx), msg);
}

void _test::expect(vector<string> &v, const char *x[], const char *msg)
{
  vector<string>::iterator i;
  int idx=0;
  for (i=v.begin(), idx=0; i!=v.end() && x[idx]; i++, idx++) {
    if (*i != x[idx]) {
      failure(idx, prt(*i), prt(x[idx]), msg);
    }
  }
}

void _test::expectnullptr(void *ptr, bool eq, const char *msg)
{
  if ((ptr==nullptr)!=eq)
    failure(prt(ptr), string(eq?"nullptr":"not nullptr"), msg);
}

void _test::print(void)
{
  if (m_log.size()>0) {
    cout << "test \'" << m_name << "\' failed:" << endl;
    for (vector<string>::iterator i=m_log.begin(); i!=m_log.end(); i++)
      cout << "\t" << *i << endl;
  }
  else
    cout << "test \'" << m_name << "\' passed" << endl;
}
