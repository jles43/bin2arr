#include "../bin2arr.hpp"
#include "bin2arr_test.hpp"

void test_default_options(void)
{
  static const char *argv[2] = {"program", "langgen_test.cpp"};
  cloptions clo(2, argv);

  STARTTEST("C");
    clo.m_opt.lang=langC;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "129", "array_size()");
    EXPECT(gen.value_type_str(), "BYTE", "value_type_str()");
  ENDTEST;
  
  STARTTEST("Pascal");
    clo.m_opt.lang=langPascal;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..128", "array_size()");
    EXPECT(gen.value_type_str(), "Byte", "value_type_str()");
  ENDTEST;
}

int main(void)
{
  test_default_options();
  return 0;
}
