// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr.hpp"

#include <iostream>
#include <fstream>
#include <string>

using namespace std;

static char usage[] = {
  "usage is: bin2arr [options] inputfile\n"
  "\n"
  "options:\t-t b(yte)|w(ord)|d(word) - array of values of type ..., default: byte\n"
  "\t\t-w N - line width in values, defaults: 16 for byte, 8 for word, 4 for dword\n"
  "\t\t-l C|P(ascal)|R(ust)|A(sm) - language, default: C\n"
  "\t\t-o outputfile, default: stdout\n"
  "\t\t-n arrayname, default: filename\n"
  "\n"
  "example:\t\'bin2arr binfile\' makes from \'binfile\' an array \'BYTE binfile[...] = {...};\' for C/C++\n"
};

int main(int argc, const char *argv[])
{
  cloptions cl(argc, argv);
  if (!cl.parse()) {
    cout << cl.error_message() << endl << endl;
    cout << usage << endl;
    return 1;
  }
  array_generator gen(cl.get_options());
  if (gen.generate())
    gen.print();
  return 0;
}

