#include <iostream>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

enum valuetype_e {
  vtByte, vtWord, vtDword
};
typedef enum valuetype_e VALUETYPE;

enum language_e {
  langC, langPascal
};
typedef enum language_e LANGUAGE;

class lang_generator {
protected:
  VALUETYPE m_vt; 
  virtual string value_type_str(void) = 0;
  virtual string array_size(void) = 0;
public:
  lang_generator(VALUETYPE vt) : m_vt(vt) {};
  ~lang_generator() {};
  virtual string first_line() = 0;
  virtual string last_line() = 0;
  unsigned int element_count(unsigned int bytes);
  string name_str(void) {return string("test_array");};
};

class c_generator : public lang_generator {
protected:
  virtual string value_type_str(void);
  virtual string array_size(void);
public:
  c_generator(VALUETYPE vt) : lang_generator(vt) {};
  virtual string first_line();
  virtual string last_line();
};

class pascal_generator: public lang_generator {
protected:
  virtual string value_type_str(void);
  virtual string array_size(void);
public:
  pascal_generator(VALUETYPE vt) : lang_generator(vt) {};
  virtual string first_line();
  virtual string last_line();
};

unsigned int lang_generator::element_count(unsigned int bytes)
{
  switch(m_vt) {
    case vtWord:
      return (bytes+1)>>1;
    case vtDword:
      return (bytes+3)>>2;
    case vtByte:
    default:
      return bytes;
  }
}

string c_generator::value_type_str(void) 
{
  switch(m_vt) {
    case vtByte:  return string("BYTE");
    case vtWord:  return string("WORD");
    case vtDword: return string("DWORD");
    default:      return string("unsigned char");
  };
};

string c_generator::array_size(void)
{
  unsigned int cnt = element_count(10923);
  return to_string(cnt);
}

string c_generator::first_line()
{
  ostringstream line;
  line << value_type_str() << " " << name_str() << "[" << array_size() << "] = {";
  return line.str();
}

string c_generator::last_line()
{
  return string("};");
}

string pascal_generator::value_type_str(void)
{
  switch(m_vt) {
    default:
    case vtByte:  return string("byte");
    case vtWord:  return string("word");
    case vtDword: return string("dword");
  };
}

string pascal_generator::array_size(void)
{
  unsigned int cnt = element_count(10923);
  string s("0..");
  s += to_string(element_count(10923)-1);
  return s;
}

string pascal_generator::first_line()
{
  ostringstream line;
  line << name_str() << ": array[" << array_size() << "] of " << value_type_str() << " = (";
  return line.str();
}

string pascal_generator::last_line()
{
  return string(");");
}

lang_generator *new_generator(LANGUAGE lang, VALUETYPE vt) {
  if (lang==langC) return new c_generator(vt);
  else if (lang==langPascal) return new pascal_generator(vt);
  else return nullptr;
};

void add_array(vector<string> &list, lang_generator *gen)
{
  list.push_back(gen->first_line());
  list.push_back(gen->last_line());
}

int main(void)
{
  vector<string> list;
  lang_generator *cgen = new_generator(langC, vtByte);
  lang_generator *pgen = new_generator(langPascal, vtWord);
  add_array(list, cgen);
  list.push_back("");
  add_array(list, pgen);
  for (vector<string>::iterator i = list.begin(); i!=list.end(); i++) {
    cout << i->c_str() << endl;
  }
  return 0;
}
