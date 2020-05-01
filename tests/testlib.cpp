#include "testlib.hpp"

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

void _test::failure(string v, string x, const char *msg)
{
  ostringstream s;
  s << msg << ": got " << v.c_str() << ", expected " << x.c_str();
  m_log.push_back(s.str());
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

void _test::print(void)
{
  if (m_log.size()>0) {
    cout << "test \'" << m_name << "\' failed:" << endl;
    for (vector<string>::iterator i=m_log.begin(); i!=m_log.end(); i++)
      cout << "\t" << i->c_str() << endl;
  }
  else
    cout << "test \'" << m_name << "\' passed" << endl;
}
