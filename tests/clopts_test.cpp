#include "../bin2arr.hpp"

void test_empty_command_line(void)
{
#define TESTNAME "empty command line"
  static const char *argv[1] = {"program"};
  cloptions(1, argv);
  
}

int main(void)
{
  test_empty_command_line();
}

