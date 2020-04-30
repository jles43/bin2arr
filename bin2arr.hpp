#ifndef _BIN2ARR_HPP_INCLUDED_
#ifndef _BIN2ARR_HPP_INCLUDED_

#include <iostream>
#include <fstream>
#include <vector>
#include <string>

using namespace std;

struct options_s {
  vector<string> input_files;
  char *value_type;
  int width;
  enum language lang;
  char *output_file;
};
typedef struct options_s OPTIONS;

class cloptions {
  int m_argc;
  char **m_argv[];
  string m_errmsg;
  OPTIONS m_opt;
public:
  cloptions(int argc, char *argv[]) : m_argc(argc), m_argv(argv) {};
  ~cloptions() {};
  bool parse();
  const char* error_message() {return m_errmsg.c_str();};
  OPTIONS &get_options(void) {return m_opt;};
};

class array_generator {
  OPTIONS &m_opt;
public:
  array_generator(OPTIONS &opt);
  ~array_generator();
  generate(void);
  generate(const char *infn);
  generate(const char *infn, const char *outfn);
};

#endif
