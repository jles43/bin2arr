// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr.hpp"

bool file_exists(string &fn)
{
  struct stat buf;
  return stat(fn.c_str(), &buf)==0;
}

void cloptions::fix_width(void)
{
  if (m_opt.width == -1) {
    switch(m_opt.valt) {
      case vtByte:
        m_opt.width = 16;
        break;
      case vtWord:
        m_opt.width = 8;
        break;
      case vtDword:
        m_opt.width = 4;
        break;
    }
  }
}

cloptions::cloptions(int argc, const char *argv[])
{
  m_argc = argc;
  m_argv = argv;
  m_errmsg = "";
  m_opt.valt = vtByte;
  m_opt.width = -1;
  m_opt.name = nullptr;
  m_opt.lang = langC;
  m_opt.output_file = nullptr;
}

void cloptions::invalid_option(string &opt)
{
  m_errmsg = "invalid option \'";
  m_errmsg += opt;
  m_errmsg += '\'';
}

void cloptions::invalid_value(const char *opt, const char *val)
{
  m_errmsg = "invalid value \'";
  m_errmsg += val;
  m_errmsg += "\' of option \'";
  m_errmsg += opt;
  m_errmsg += '\'';
}

void cloptions::set_l(const char *val)
{
  string v(val);
  if (v=="C")
    m_opt.lang = langC;
  else if (v=="P" || v=="Pascal")
    m_opt.lang = langPascal;
  else if (v=="R" || v=="Rust")
    m_opt.lang = langRust;
  else if (v=="A" || v=="Asm")
    m_opt.lang = langAsm;
  else
    invalid_value("-l", val);
}

void cloptions::set_w(const char *val)
{
  char *errpos = nullptr;
  int w = strtol(val, &errpos, 10);
  if (*errpos=='\0' && w>0)
    m_opt.width = w;
  else
    invalid_value("-w", val);
}

void cloptions::set_t(const char *val)
{
  string v(val);
  if (v=="b" || v=="byte") 
    m_opt.valt = vtByte;
  else if (v=="w" || v=="word") 
    m_opt.valt = vtWord;
  else if (v=="d" || v=="dword")
    m_opt.valt = vtDword;
  else
    invalid_value("-t", val);
}

void cloptions::set_o(const char *val)
{
  m_opt.output_file = val;
}

void cloptions::set_n(const char *val)
{
  m_opt.name = val;
}

/*
 * все входные файлы (включая обработку wildcards в Unix) идут в m_opt.input_files;
 * отдельно обрабатываются опции
 */
bool cloptions::parse(void)
{
  int i;
  if (m_argc==1) {
    m_errmsg = "no parameters";
    return false;
  }
  for (i=1; i<m_argc && m_errmsg.length()==0; ) {
    string arg(m_argv[i++]);
    if (arg.at(0)=='-') { // опция
      if (arg.length()!=2) {
        invalid_option(arg);
      }
      else if (i<m_argc) {
        const char *optval = m_argv[i++];
        switch(arg.at(1)) {
          case 't':   // тип элемента массива
            set_t(optval);
            break;
          case 'w':   // ширина строки в элементах массива
            set_w(optval);
            break;
          case 'l':   // язык
            set_l(optval);
            break;
          case 'o':   // имя выходного файла
            set_o(optval);
            break;
          case 'n':   // имя массива
            set_n(optval);
            break;
          default:
            invalid_option(arg);
            break;
        }
      }
      else {
        m_errmsg = "no value for option \'";
        m_errmsg += arg;
        m_errmsg += '\'';
      }
    }
    else {  // это имя входного файла
      if (file_exists(arg))
        m_opt.input_files.push_back(arg);
      else {
        m_errmsg = "file \"";
        m_errmsg += arg;
        m_errmsg += "\" doesn't exist";
      }
    }
  }
  fix_width();
  return m_errmsg.length()==0;
}
