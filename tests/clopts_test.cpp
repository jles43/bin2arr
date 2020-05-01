#include "../bin2arr.hpp"

#include "testlib.hpp"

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

int main(void)
{
  test_empty_command_line();
}

