#include "bin2arr.hpp"

unsigned int file_length(const char *inf)
{
  struct stat buf;
  stat(inf, &buf);
  return (unsigned int)buf.st_size;
}

const char *lang_generator::name(string &inf, int seqnum)
{
  if (m_opt.name != nullptr) {
    m_name = m_opt.name;
    if (seqnum > 0) {
      m_name += '_';
      m_name += to_string(seqnum);
    }
  } else {
    m_name = "";
    if (!(isalpha(inf.at(0)) || inf.at(0)=='_'))
      m_name += '_';
    for (int i=0; i<inf.length(); i++) {
      if (isalnum(inf.at(i)))
        m_name += inf.at(i);
      else
        m_name.at(i)='_';
    }
  }
  return m_name.c_str();
}

const char *c_generator::value_type_str(void) {
  switch(m_opt.valt) {
    case vtByte: return "BYTE";
    case vtWord: return "WORD";
    case vtDword: return "DWORD";
    default: return "unsigned char";
  }
};

const char *c_generator::array_size(unsigned int filelen)
{
  static char buf[32];
  unsigned int asz;
  switch(m_opt.valt) {
    case vtByte:
      asz = filelen;
      break;
    case vtWord:
      asz = (filelen+1)>>1;
      break;
    case vtDword:
      asz = (filelen+3)>>2;
      break;
    default:
      asz = 0;
      break;
  }
  if (asz)
    strcpy(buf, to_string(asz).c_str());
  else
    buf[0]='\0';
  return buf;
}

string c_generator::first_line(string &inf, int seqnum)
{
  ostringstream line;
  line << value_type_str() << " " << name(inf, seqnum) << "[" << array_size(file_length(inf.c_str())) << "] = {";
  return line.str();
}

string c_generator::last_line(void)
{
  return string("};");
}

const char *pascal_generator::value_type_str(void) {
  switch(m_opt.valt) {
    case vtByte: 
    default:      return "Byte";
    case vtWord:  return "Word";
    case vtDword: return "Dword";
  }
};

const char *pascal_generator::array_size(unsigned int filelen)
{
  static char buf[32];
  int i=0;
  unsigned int asz;
  strcpy(buf, "0..");
  switch(m_opt.valt) {
    case vtByte:
    default:
      asz = filelen;
      break;
    case vtWord:
      asz = (filelen+1)>>1;
      break;
    case vtDword:
      asz = (filelen+3)>>2;
      break;
  }
  if (asz)
    strcat(buf, to_string(asz-1).c_str());
  else
    buf[0]='\0';
  return buf;
}

string pascal_generator::first_line(string &inf, int seqnum)
{
  ostringstream line;
  line << name(inf, seqnum) << ": array[" << array_size(file_length(inf.c_str())) 
    << "] of " << value_type_str() << " = (";
  return line.str();
}

string pascal_generator::last_line(void)
{
  return string(");");
}
