// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "bin2arr.hpp"
#include "strbuild.hpp"

// генерирует все массивы, заданные на входе
bool array_generator::generate(void)
{
  m_errmsg = "";
  if (m_text.size()>0)
    m_text.erase(m_text.begin(), m_text.end()); // чистим текст
  lang_generator *gen = lang_generator::create_langgen(m_opt);
  if (gen == nullptr) {
    m_errmsg = "can\'t create language generator: invalid language set";
    return false;
  }
  vector<string>::iterator infn;
  int seqnum = m_opt.input_files.size()>1?1:0;
  for (infn=m_opt.input_files.begin(); infn!=m_opt.input_files.end(); infn++, seqnum++) {
    gen->generate(m_text, *infn, seqnum);
  }
  return true;
}

void array_generator::print(void)
{
  vector<string>::iterator i;
  strbuilder output;
  for (i=m_text.begin(); i!=m_text.end(); i++) {
    output << *i << '\n';
  }
  string o = output.str();
  if (m_opt.output_file == nullptr) {
    cout << o;
  } else {
    ofstream os(m_opt.output_file);
    os.write(o.c_str(), strlen(o.c_str()));
  }
}
