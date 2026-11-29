// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr.hpp"

#include <stdio.h>

string to_string(int x)
{
  char buf[32];
  snprintf(buf, 31, "%d", x);
  string str(buf);
  return str;
}

ostream& operator << (ostream& os, string &s)
{
  os << s.c_str();
  return os;
}


