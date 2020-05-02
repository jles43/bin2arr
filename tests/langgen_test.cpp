#include "../bin2arr.hpp"
#include "bin2arr_test.hpp"

static unsigned char testbuf[256];

void test_default_options(void)
{
  static const char *argv[2] = {"program", "test1.bin"};
  cloptions clo(2, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_default_options\' cancelled" << endl;
    return;
  }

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

void test_value_type(void)
{
  string testfile("test1.bin");
  static const char *argv[4] = {"program", "test1.bin", "-t", "b"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_value_type\' cancelled" << endl;
    return;
  }
  
  STARTTEST("C/word");
    clo.m_opt.lang=langC;
    clo.m_opt.valt=vtWord;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "65", "array_size()");
    EXPECT(gen.value_type_str(), "WORD", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "WORD test1_bin[128] = {", "first_line()");
    EXPECT(gen.last_line().c_str(), "};", "last_line()");
  ENDTEST;
  
  STARTTEST("C/dword");
    clo.m_opt.lang=langC;
    clo.m_opt.valt=vtDword;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "33", "array_size()");
    EXPECT(gen.value_type_str(), "DWORD", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "DWORD test1_bin[64] = {", "first_line()");
    EXPECT(gen.last_line().c_str(), "};", "last_line()");
  ENDTEST;
  
  STARTTEST("Pascal/word");
    clo.m_opt.lang=langPascal;
    clo.m_opt.valt=vtWord;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..64", "array_size()");
    EXPECT(gen.value_type_str(), "Word", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "test1_bin: array[0..127] of Word = (", "first_line()");
    EXPECT(gen.last_line().c_str(), ");", "last_line()");
  ENDTEST;
 
  STARTTEST("Pascal/dword");
    clo.m_opt.lang=langPascal;
    clo.m_opt.valt=vtDword;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..32", "array_size()");
    EXPECT(gen.value_type_str(), "Dword", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "test1_bin: array[0..63] of Dword = (", "first_line()");
    EXPECT(gen.last_line().c_str(), ");", "last_line()");
  ENDTEST;

}

void test_array_name(void)
{
  string testfile("test1.bin");
  string testfile2("1test.bin");
  static const char *argv[4] = {"program", "test1.bin", "-n", "myarray"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_value_type\' cancelled" << endl;
    return;
  }
  
  STARTTEST("array name specified");
    c_generator gen(clo.m_opt);
    EXPECT(gen.name(testfile, -1), "myarray", "name(), not numbered(-1)");
    EXPECT(gen.name(testfile, 0), "myarray", "name(), not numbered(0)");
    EXPECT(gen.name(testfile, 18), "myarray_18", "name(), numbered");
  ENDTEST;
  
  STARTTEST("array name not specified");
    clo.m_opt.name = nullptr;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.m_opt.name, nullptr, "options.name");
    EXPECT(gen.name(testfile, -1), "test1_bin", "name(), not numbered(-1)");
    EXPECT(gen.name(testfile, 0), "test1_bin", "name(), not numbered(0)");
    EXPECT(gen.name(testfile, 18), "test1_bin", "name(), numbered");
    testfile2 = "1test.bin";
    EXPECT(gen.name(testfile2, 0), "_1test_bin", "name(\"1test.bin\", 0)");
    testfile2 = "-test.bin";
    EXPECT(gen.name(testfile2, 0), "__test_bin", "name(\"-test.bin\", 0)");
  ENDTEST;
}

int main(void)
{
  test_default_options();
  test_value_type();
  test_array_name();
  return 0;
}
