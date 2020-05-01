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

  STARTTEST("-t b");
    argv[3]="b";
    cloptions clo(4, argv);
    bool res = clo.parse();
    EXPECT(res, true, "parse()");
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
    EXPECT(clo.m_opt.valt, vtWord, "value type");
    EXPECT(clo.m_opt.width, 8, "width");
    EXPECT(clo.m_opt.name, nullptr, "name");
    EXPECT(clo.m_opt.lang, langC, "lang");
    EXPECT(clo.m_opt.output_file, nullptr, "output_file");
  ENDTEST;
  
}

int main(void)
{
  test_empty_command_line();
  test_set_type();
}

