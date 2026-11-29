// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "strbuild.hpp"

#include <stdio.h>

strbuilder& strbuilder::operator << (int x)
{
  char buf[32];
  snprintf(buf, 30, "%d", x);
  m_str += buf;
  return *this;
}

