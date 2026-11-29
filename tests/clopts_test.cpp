// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "../bin2arr.hpp"
#include "bin2arr_test.hpp"

void test_empty_command_line(void)
{
  STARTTEST("empty command line");
  static const char *argv[1] = {"program"};
  cloptions clo(1, argv);
  bool res = clo.parse();
  EXPECT(res, false, "parse()");
  EXPECT(clo.m_errmsg, "no parameters", "error message");
  ENDTEST;
}

void test_input_files(void)
{
  STARTTEST("input file doesn\'t exist");
    static const char *argv[2] = {"program", "not_existing_file"};
    cloptions clo(2, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist", "error message");
  ENDTEST;
  
  STARTTEST("not existing file before invalid option");
    static const char *argv[3] = {"program", "not_existing_file", "-abc"};
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist", "error message");
  ENDTEST;
  
  STARTTEST("not existing file after invalid option");
    static const char *argv[3] = {"program", "-abc", "not_existing_file"};
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid option \'-abc\'", "error message");
  ENDTEST;
  
  STARTTEST("not existing file before existing one");
    static const char *argv[3] = {"program", "not_existing_file", "clopts_test.cpp"};
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist", "error message");
    EXPECT(clo.m_opt.input_files.size(), 0, "count of input filenames");
  ENDTEST;
  
  STARTTEST("not existing file after existing one");
    static const char *argv[3] = {"program", "clopts_test.cpp", "not_existing_file"};
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist", "error message");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
  ENDTEST;
  
  STARTTEST("input file exists");
    static const char *argv[2] = {"program", "clopts_test.cpp"};
    cloptions clo(2, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("two input file exist");
    static const char *argv[3] = {"program", "clopts_test.cpp", "Makefile"};
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 2, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;

}

void test_set_type(void)
{
  static const char *argv[4] = {"program", "clopts_test.cpp", "-t", NULL};
  
  STARTTEST("-t without value");
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "no value for option \'-t\'", "error message");
  ENDTEST;

  STARTTEST("-t with wrong value");
    argv[3]="u";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid value \'u\' of option \'-t\'", "error message");
  ENDTEST;

  STARTTEST("-t b");
    argv[3]="b";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-t byte");
    argv[3]="byte";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-t w");
    argv[3]="w";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtWord, "value type");
    EXPECT(clo.m_opt.width, 8, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-t word");
    argv[3]="word";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtWord, "value type");
    EXPECT(clo.m_opt.width, 8, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-t d");
    argv[3]="d";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtDword, "value type");
    EXPECT(clo.m_opt.width, 4, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-t dword");
    argv[3]="dword";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtDword, "value type");
    EXPECT(clo.m_opt.width, 4, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
}

void test_set_width(void)
{
  static const char *argv[4] = {"program", "clopts_test.cpp", "-w", NULL};
  
  STARTTEST("-w without value");
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "no value for option \'-w\'", "error message");
  ENDTEST;

  STARTTEST("-w with non-integer value");
    argv[3]="x";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid value \'x\' of option \'-w\'", "error message");
  ENDTEST;

  STARTTEST("-w with negative value");
    argv[3]="-10";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid value \'-10\' of option \'-w\'", "error message");
  ENDTEST;

  STARTTEST("-w 0");
    argv[3]="0";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid value \'0\' of option \'-w\'", "error message");
  ENDTEST;

  STARTTEST("-w 8");
    argv[3]="8";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 8, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
}

void test_set_language(void)
{
  static const char *argv[4] = {"program", "clopts_test.cpp", "-l", NULL};
  
  STARTTEST("-l without value");
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "no value for option \'-l\'", "error message");
  ENDTEST;

  STARTTEST("-l with wrong value");
    argv[3]="u";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid value \'u\' of option \'-l\'", "error message");
  ENDTEST;

  STARTTEST("-l C");
    argv[3]="C";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-l P");
    argv[3]="P";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langPascal, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-l Pascal");
    argv[3]="Pascal";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langPascal, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-l R");
    argv[3]="R";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langRust, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-l Rust");
    argv[3]="Rust";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langRust, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;

  STARTTEST("-l A");
    argv[3]="A";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langAsm, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;

  STARTTEST("-l Asm");
    argv[3]="Asm";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langAsm, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
}

void test_set_outputfile(void)
{
  static const char *argv[4] = {"program", "clopts_test.cpp", "-o", NULL};
  
  STARTTEST("-o without value");
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "no value for option \'-o\'", "error message");
  ENDTEST;

  STARTTEST("-o outfile.txt");
    argv[3]="outfile.txt";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, "outfile.txt", "output_file");
  ENDTEST;
}

void test_set_arrayname(void)
{
  static const char *argv[4] = {"program", "clopts_test.cpp", "-n", NULL};
  
  STARTTEST("-n without value");
    cloptions clo(3, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "no value for option \'-n\'", "error message");
  ENDTEST;

  STARTTEST("-n test_array");
    argv[3]="test_array";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, "test_array", "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
}

void test_combined_options(void)
{
  STARTTEST("invalid option, length>2");
    static const char *argv[7] = {"program", "clopts_test.cpp", "-t", "w", "-abc", "-w", "12"};
    cloptions clo(7, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid option \'-abc\'", "error message");
  ENDTEST;
  
  STARTTEST("invalid option, wrong letter");
    static const char *argv[7] = {"program", "clopts_test.cpp", "-t", "w", "-q", "-w", "12"};
    cloptions clo(7, argv);
    bool res = clo.parse();
    EXPECT(res, false, "parse()");
    EXPECT(clo.m_errmsg, "invalid option \'-q\'", "error message");
  ENDTEST;
  
  STARTTEST("-t w -w 12");
    static const char *argv[6] = {"program", "clopts_test.cpp", "-t", "w", "-w", "12"};
    cloptions clo(6, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_errmsg, "", "error message");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtWord, "value type");
    EXPECT(clo.m_opt.width, 12, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
  STARTTEST("-l P -o 12 -n x, two input files");
    static const char *argv[9] = {"program", "clopts_test.cpp", "-l", "P", "-o", "12", "-n", "x", "testlib.cpp"};
    cloptions clo(9, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_errmsg, "", "error message");
    EXPECT(clo.m_opt.input_files.size(), 2, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtByte, "value type");
    EXPECT(clo.m_opt.width, 16, "width");
    EXPECT(clo.m_opt.name, "x", "name");
    EXPECT(clo.m_opt.lang, langPascal, "lang");
    EXPECT(clo.m_opt.output_file, "12", "output_file");
  ENDTEST;

}

int main(void)
{
  test_empty_command_line();
  test_input_files();
  test_set_type();
  test_set_width();
  test_set_language();
  test_set_outputfile();
  test_set_arrayname();
  test_combined_options();
  return 0;
}
