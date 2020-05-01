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
  STARTTEST("-t w -w 12");
    static const char *argv[6] = {"program", "clopts_test.cpp", "-t", "w", "-w", "12"};
    cloptions clo(6, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
    EXPECT(clo.m_opt.input_files.size(), 1, "count of input filenames");
    EXPECT(clo.m_opt.valt, vtWord, "value type");
    EXPECT(clo.m_opt.width, 12, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
}

int main(void)
{
  test_empty_command_line();
  test_set_type();
  test_set_width();
  test_set_language();
  test_set_outputfile();
  test_set_arrayname();
  test_combined_options();
}

