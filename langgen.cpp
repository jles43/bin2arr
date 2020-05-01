#include "bin2arr.hpp"

string c_generator::first_line(string &inf, int seqnum)
{
  ostringstream line;
  line << value_type_str() << " " << name(inf, seqnum) << "[" << array_size() << "] = {";
  return line.str();
}

string c_generator::last_line(void)
{
  return string("};");
}

string pascal_generator::first_line(string &inf, int seqnum)
{
  ostringstream line;
  line << name(inf, seqnum) << ": array[" << array_size() << "] of " << value_type_str() << " = (";
  return line.str();
}

string pascal_generator::last_line(void)
{
  return string(");");
}
