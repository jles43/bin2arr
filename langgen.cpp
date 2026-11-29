// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr.hpp"
#include "strbuild.hpp"

unsigned int file_length(const char *inf)
{
  struct stat buf;
  stat(inf, &buf);
  return (unsigned int)buf.st_size;
}

lang_generator* lang_generator::create_langgen(OPTIONS &opt)
{
  switch (opt.lang) {
    case langC: return new c_generator(opt);
    case langPascal: return new pascal_generator(opt);
    case langRust: return new rust_generator(opt);
    case langAsm: return new asm_generator(opt);
    default: return nullptr;
  }
}

int lang_generator::data_width(void)
{
  switch (m_opt.valt) {
    case vtByte:
    default:
      return 1;
    case vtWord:
      return 2;
    case vtDword:
      return 4;
  }
}

void lang_generator::format_data(char *outbuf, unsigned long data, int datawidth)
{
  sprintf(outbuf, "%0*x", datawidth*2, data);
}

unsigned long lang_generator::fix_data(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth)
{
  unsigned long result = 0, shift = 0;
  while (datawidth>0 && ofs<len) {
    result |= ((unsigned long)buf[ofs++])<<shift;
    shift+=8;
    datawidth--;
  }
  return result;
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
        m_name += '_';
    }
  }
  return m_name.c_str();
}

string lang_generator::first_line(string &inf, int seqnum)
{
  return first_line(inf, seqnum, file_length(inf.c_str()));
}

// выводит строку значений из буфера buf длиной len, начиная с текущей позиции в буфере ofs
// на выходе ofs указывает на следующий необработанный байт.
string lang_generator::data_line(unsigned char *buf, unsigned int len, unsigned int &ofs)
{
  int w = line_width();
  int dw = data_width();
  strbuilder line;
  line << "  "; // два пробела отступа в начале строки
  for (int i=0; i<w && ofs<len; i++, ofs+=dw) {
    if (i) line << ",";
    line << data_item(buf, len, ofs, dw);
  }
  if (ofs<len) line << ",";
  return line.str();
}

bool lang_generator::generate(vector<string> &text, string &infn, int seqnum)
{
  unsigned int flen = file_length(infn.c_str());
  text.push_back(first_line(infn, seqnum, flen));
  ifstream is(infn.c_str(), ios::binary);
  unsigned char *buf = new unsigned char[flen];
  is.read((char *)buf, flen);
  unsigned int pos = 0;
  while (pos < flen) {
    text.push_back(data_line(buf, flen, pos));
  }
  string footer = last_line();
  if (!footer.empty())
    text.push_back(footer);
  return true;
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

const char *c_generator::data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int width)
{
  static char outbuf[32];
  unsigned long data;
  outbuf[0]='0';
  outbuf[1]='x';
  format_data(outbuf+2, fix_data(buf, len, ofs, width), width);
  return outbuf;
}

string c_generator::first_line(string &inf, int seqnum, unsigned int flen)
{
  strbuilder line;
  line << value_type_str() << " " << name(inf, seqnum) << "[" << array_size(flen) << "] = { // file: " << inf;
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
}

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

const char *pascal_generator::data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int width)
{
  static char outbuf[32];
  unsigned long data;
  outbuf[0]='$';
  format_data(outbuf+1, fix_data(buf, len, ofs, width), width);
  return outbuf;
}

string pascal_generator::first_line(string &inf, int seqnum, unsigned int flen)
{
  strbuilder line;
  line << name(inf, seqnum) << ": array[" << array_size(flen) << "] of " << value_type_str() << " = ( { file: " << inf << " }";
  return line.str();
}

string pascal_generator::last_line(void)
{
  return string(");");
}

const char *rust_generator::value_type_str(void) {
  switch(m_opt.valt) {
    case vtByte: 
    default:      return "u8";
    case vtWord:  return "u16";
    case vtDword: return "u32";
  }
}

const char *rust_generator::array_size(unsigned int filelen)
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

// то же самое, что и c_generator::data_item
const char *rust_generator::data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int width)
{
  static char outbuf[32];
  unsigned long data;
  outbuf[0]='0';
  outbuf[1]='x';
  format_data(outbuf+2, fix_data(buf, len, ofs, width), width);
  return outbuf;
}

string rust_generator::first_line(string &inf, int seqnum, unsigned int flen)
{
  strbuilder line;
  line << "let " << name(inf, seqnum) << ": [" << value_type_str() << "; " << array_size(flen) 
       << "] = [ // file: " << inf;
  return line.str();
}

string rust_generator::last_line(void)
{
  return string("];");
}

const char *asm_generator::value_type_str(void)
{
  switch (m_opt.valt) {
    case vtWord: return "WORD";
    case vtDword: return "DWORD";
    default: return "BYTE";
  }
}

string asm_generator::first_line(string &inf, int seqnum, unsigned int filelen)
{
  name(inf, seqnum);
  strbuilder line;
  if (filelen == 0)
    line << m_name << " LABEL " << value_type_str() << " ";
  line << "; file: " << inf;
  return line.str();
}

const char *asm_generator::data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int width)
{
  static char outbuf[32];
  // A leading zero distinguishes hexadecimal values starting with A-F from symbols.
  sprintf(outbuf, "0%0*lxh", width * 2, fix_data(buf, len, ofs, width));
  return outbuf;
}

string asm_generator::data_line(unsigned char *buf, unsigned int len, unsigned int &ofs)
{
  const char *directive = "DB ";
  switch (m_opt.valt) {
    case vtWord: directive = "DW "; break;
    case vtDword: directive = "DD "; break;
    default: break;
  }
  strbuilder line;
  if (ofs == 0 && !m_name.empty())
    line << m_name << " ";
  else
    line << "  ";
  line << directive;

  int width = data_width();
  int values_per_line = line_width();
  for (int i = 0; i < values_per_line && ofs < len; ++i, ofs += width) {
    if (i > 0)
      line << ",";
    line << data_item(buf, len, ofs, width);
  }
  return line.str();
}
