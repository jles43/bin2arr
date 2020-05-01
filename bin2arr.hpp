#ifndef _BIN2ARR_HPP_INCLUDED_
#define _BIN2ARR_HPP_INCLUDED_

#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>

#ifdef __TEST__
#define private public
#define protected public
#endif

using namespace std;

enum valuetype_e {
  vtByte, vtWord, vtDword
};
typedef enum valuetype_e VALUETYPE;
enum language_e {
  langC, langPascal
};
typedef enum language_e LANGUAGE;

struct options_s {
  vector<string> input_files; // входные файлы - может быть несколько
  VALUETYPE valt;             // тип значения: vtByte, vtWord, vtDword
  int width;                  // ширина строки в элементах массива
  const char *name;           // имя массива. если nullptr, то делать имя из имени вх.файла
  LANGUAGE lang;              // язык: langC, langPascal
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
  const char *name(string& inf, int seqnum);
  virtual const char *array_size(unsigned int filelen) = 0;
  virtual const char *value_type_str(void) = 0;
public:
  lang_generator(OPTIONS &opt) : m_opt(opt) {};
  virtual string first_line(string &inf, int seqnum) = 0;
  virtual string last_line(void) = 0;
};
class c_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int filelen);
public:
  c_generator(OPTIONS &opt) : lang_generator(opt) {};
  virtual string first_line(string &inf, int seqnum);
  virtual string last_line(void);
};
class pascal_generator : public lang_generator {
protected:
  virtual const char *value_type_str(void);
  virtual const char *array_size(unsigned int filelen);
public:
  pascal_generator(OPTIONS &opt) : lang_generator(opt) {};
  virtual string first_line(string &inf, int seqnum);
  virtual string last_line(void);
};

class array_generator {
private:
  OPTIONS &m_opt;
  const char *value_type_str(void);
  string array_size(string &inpf);
  string first_line(string &inpf, int seqnum);
  string last_line(void);
public:
  array_generator(OPTIONS &opt): m_opt(opt) {};
  ~array_generator() {};
  void generate(void);
  //generate(const char *infn);
  //generate(const char *infn, const char *outfn);
};

#endif
