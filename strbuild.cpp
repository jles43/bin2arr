#include "strbuild.hpp"

#include <stdio.h>

strbuilder& strbuilder::operator << (int x)
{
  char buf[32];
  snprintf(buf, 30, "%d", x);
  m_str += buf;
  return *this;
}

