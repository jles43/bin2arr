// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#ifndef _BIN2ARR_HPP_INCLUDED_
#define _BIN2ARR_HPP_INCLUDED_

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <string.h>
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <sys/stat.h>

#ifdef __WATCOMC__
#define nullptr 0
#endif

#ifdef __TEST__
#define private public
#define protected public
#endif

using namespace std;

#ifdef __WATCOMC__
string to_string(int);
ostream& operator << (ostream&, string&);
#endif

enum valuetype_e {
  vtByte, vtWord, vtDword
};
typedef enum valuetype_e VALUETYPE;
enum language_e {
  langC, langPascal, langRust, langAsm
};
typedef enum language_e LANGUAGE;

struct options_s {
  vector<string> input_files; // входные файлы - может быть несколько
  VALUETYPE valt;             // тип значения: vtByte, vtWord, vtDword
  int width;                  // ширина строки в элементах массива
  const char *name;           // имя массива. если nullptr, то делать имя из имени вх.файла
  LANGUAGE lang;              // язык вывода
  const char *output_file;    // имя выходного файла. если nullptr, выводить в stdout
};
typedef struct options_s OPTIONS;

class cloptions {
private:
  int m_argc;
  const char **m_argv;
  string m_errmsg;
  OPTIONS m_opt;
  void fix_width(void);
  void set_t(const char *val);
  void set_w(const char *val);
  void set_l(const char *val);
  void set_o(const char *val);
  void set_n(const char *val);
  void invalid_option(string &opt);
  void invalid_value(const char *opt, const char *val);
public:
  cloptions(int argc, const char *argv[]);
  ~cloptions() {};
  bool parse(void);
  const char* error_message() {return m_errmsg.c_str();};
  OPTIONS &get_options(void) {return m_opt;};
};

class lang_generator {
protected:
  OPTIONS &m_opt;
  string m_name;
  unsigned long fix_data(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth);
  int data_width(void);
  int line_width(void) { return m_opt.width; };
  const char *name(string& inf, int seqnum);
  void format_data(char *outbuf, unsigned long data, int datawidth);
  virtual const char *array_size(unsigned int filelen) = 0;
  virtual const char *value_type_str(void) = 0;
  virtual const char *data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth) = 0;
  virtual string first_line(string &inf, int seqnum);
  virtual string first_line(string &inf, int seqnum, unsigned int filelen) = 0;
  virtual string last_line(void) = 0;
  virtual string data_line(unsigned char *buf, unsigned int len, unsigned int &ofs);
public:
  lang_generator(OPTIONS &opt) : m_opt(opt) {};
  static lang_generator *create_langgen(OPTIONS &opt);
  bool generate(vector<string> &text, string &infn, int seqnum);
};

class c_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int filelen);
  #ifdef __WATCOMC__
  virtual string first_line(string &inf, int seqnum) {return lang_generator::first_line(inf, seqnum);};
  #else
  using lang_generator::first_line;
  #endif
  virtual string first_line(string &inf, int seqnum, unsigned int filelen);
  virtual string last_line(void);
  virtual const char *data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth);
public:
  c_generator(OPTIONS &opt) : lang_generator(opt) {};
};
class pascal_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int filelen);
  #ifdef __WATCOMC__
  virtual string first_line(string &inf, int seqnum) {return lang_generator::first_line(inf, seqnum);};
  #else
  using lang_generator::first_line;
  #endif
  virtual string first_line(string &inf, int seqnum, unsigned int filelen);
  virtual string last_line(void);
  virtual const char *data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth);
public:
  pascal_generator(OPTIONS &opt) : lang_generator(opt) {};
};
class rust_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int filelen);
  #ifdef __WATCOMC__
  virtual string first_line(string &inf, int seqnum) {return lang_generator::first_line(inf, seqnum);};
  #else
  using lang_generator::first_line;
  #endif
  virtual string first_line(string &inf, int seqnum, unsigned int filelen);
  virtual string last_line(void);
  virtual const char *data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth);
public:
  rust_generator(OPTIONS &opt) : lang_generator(opt) {};
};

class asm_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int) { return ""; }
  virtual string first_line(string &inf, int seqnum, unsigned int filelen);
  virtual string last_line(void) { return string(); }
  virtual const char *data_item(unsigned char *buf, unsigned int len, unsigned int ofs, int datawidth);
  virtual string data_line(unsigned char *buf, unsigned int len, unsigned int &ofs);
public:
  asm_generator(OPTIONS &opt) : lang_generator(opt) {};
};

class array_generator {
private:
  OPTIONS &m_opt;
  vector<string> m_text;
  string m_errmsg;
public:
  array_generator(OPTIONS &opt): m_opt(opt) {};
  ~array_generator() {};
  bool generate(void);
  void print(void);
};

#endif
