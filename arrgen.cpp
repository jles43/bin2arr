#include "bin2arr.hpp"

/*
 * Возвращает имя типа элемента массива
 */
const char *array_generator::value_type_str(void)
{
  switch(m_opt.lang) {
    case langC:
    default:
      switch(m_opt.valt) {
        case vtByte:
          return "BYTE";
        case vtWord:
          return "WORD";
        case vtDword:
          return "DWORD";
        default:
          return "unsigned char";
      }
    case langPascal:
      switch(m_opt.valt) {
        case vtByte:
        default:
          return "byte";
        case vtWord:
          return "word";
        case vtDword:
          return "dword";
      }
  }
}

/*
 * Вычисляет размер массива в элементах типа m_opt.valt
 */
string array_generator::array_size(string &inf)
{
  struct stat buf;
  if (stat(inf.c_str(), &buf)==0) {
    unsigned int fs = (unsigned int)buf.st_size;
    switch(m_opt.valt) {
      case vtByte: 
      default:
        break; // fs не изменяется
      case vtWord:
        fs = (fs+1)>>1;
        break;
      case vtDword:
        fs = (fs+3)>>2;
        break;
      if (m_opt.lang==langC)
        return to_string(fs);
      else if (m_opt.lang==langPascal) {
        string s("0..");
        s += to_string(fs-1);
        return s;
      }
      return to_string(fs);
    }
  } else {
    return string("");
  }
}

/*
 * Генерирует образ массива. Входные данные - в m_opt.
 * Входных файлов может быть много.
 */
void array_generator::generate(void)
{
  vector<string> array;
  int num = 1;
  char *separator=nullptr;
  for (vector<string>::iterator i=m_opt.input_files.begin();
       i!=m_opt.input_files.end(); i++, num++) {
    // *i - имя входного файла
    if (separator!=nullptr)
      array.push_back(separator);
    ifstream is(*i);  // входной файл
    array.push_back(first_line(*i, num));
    
    array.push_back(last_line());
    separator = "";
  }
}

string array_generator::first_line(string &inpf, int seqnum)
{
  ostringstream line;
  line << value_type_str() << " ";
  if (m_opt.name==nullptr)
    line << name_from_file(inpf);
  if (m_opt.input_files.size()==1)
    line << name;
  else
    line << numbered_name(seqname);
  line << "[" << array_size(inpf) << "] = {";
  return string(ss.str());
}

string array_generator::last_line(void)
{
  return string("};");
}
