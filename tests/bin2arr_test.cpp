// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr_test.hpp"

string _bin2arr_test::prt(VALUETYPE v)
{
  switch(v) {
    case vtByte: return string("vtByte");
    case vtWord: return string("vtWord");
    case vtDword: return string("vtDword");
    default: return string("unknown");
  }
}

string _bin2arr_test::prt(LANGUAGE v)
{
  switch(v) {
    case langC: return string("langC");
    case langPascal: return string("langPascal");
    case langAsm: return string("langAsm");
    default: return string("unknown");
  }
}

void _bin2arr_test::expect(VALUETYPE val, VALUETYPE expected, const char *msg)
{
  if (val!=expected)
    failure(prt(val), prt(expected), msg);
}

void _bin2arr_test::expect(LANGUAGE val, LANGUAGE expected, const char *msg)
{
  if (val!=expected)
    failure(prt(val), prt(expected), msg);
}
