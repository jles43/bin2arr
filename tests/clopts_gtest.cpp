// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include <limits.h>
#include <bin2arr.hpp>
#include <gtest/gtest.h>

// Test empty command line

TEST(CommandLineOptions, EmptyCommandLine) {
  static const char *argv[1] = {"program"};
  cloptions clo(1, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "no parameters");
}

TEST(CommandLineInputFile, NotExists) {
  static const char *argv[2] = {"program", "not_existing_file"};
  cloptions clo(2, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist");
}

TEST(CommandLineInputFile, NotExistsAndBeforeInvOption) {
  static const char *argv[3] = {"program", "not_existing_file", "-abc"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist");
}

TEST(CommandLineInputFile, NotExistsAndAfterInvOption) {
  static const char *argv[3] = {"program", "-abc", "not_existing_file"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid option \'-abc\'");
}

TEST(CommandLineInputFile, NotExistsAndBeforeExistingOne) {
  static const char *argv[3] = {"program", "not_existing_file", "clopts_gtest.cpp"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist");
  EXPECT_EQ(clo.m_opt.input_files.size(), 0);
}

TEST(CommandLineInputFile, NotExistsAndAfterExistingOne) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "not_existing_file"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "file \"not_existing_file\" doesn\'t exist");
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
}

TEST(CommandLineInputFile, FileExists) {
  static const char *argv[2] = {"program", "clopts_gtest.cpp"};
  cloptions clo(2, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineInputFile, TwoFilesExist) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "Makefile"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 2);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, WithoutValue) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "-t"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "no value for option \'-t\'");
}

TEST(CommandLineValueType, WrongValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "u"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid value \'u\' of option \'-t\'");
}

TEST(CommandLineValueType, BLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "b"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, Byte) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "byte"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, WLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "w"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtWord);
  EXPECT_EQ(clo.m_opt.width, 8);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, Word) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "word"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtWord);
  EXPECT_EQ(clo.m_opt.width, 8);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, DLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "d"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtDword);
  EXPECT_EQ(clo.m_opt.width, 4);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineValueType, Dword) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-t", "dword"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtDword);
  EXPECT_EQ(clo.m_opt.width, 4);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineSetWidth, WithoutValue) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "-w"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "no value for option \'-w\'");
}

TEST(CommandLineSetWidth, NonIntegerValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-w", "x"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid value \'x\' of option \'-w\'");
}

TEST(CommandLineSetWidth, NegativeValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-w", "-10"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid value \'-10\' of option \'-w\'");
}

TEST(CommandLineSetWidth, ZeroValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-w", "0"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid value \'0\' of option \'-w\'");
}

TEST(CommandLineSetWidth, Eight) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-w", "8"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_TRUE(res);
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 8);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, WithoutValue) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "-l"};
  cloptions clo(3, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "no value for option \'-l\'");
}

TEST(CommandLineLanguage, WrongValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "x"};
  cloptions clo(4, argv);
  bool res = clo.parse();
  EXPECT_FALSE(res);
  EXPECT_EQ(clo.m_errmsg, "invalid value \'x\' of option \'-l\'");
}

TEST(CommandLineLanguage, WrongCharacterCase) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "c"};
  cloptions clo_c(4, argv);
  EXPECT_FALSE(clo_c.parse());
  EXPECT_EQ(clo_c.m_errmsg, "invalid value \'c\' of option \'-l\'");
  argv[3]="p";
  cloptions clo_p(4, argv);
  EXPECT_FALSE(clo_p.parse());
  EXPECT_EQ(clo_p.m_errmsg, "invalid value \'p\' of option \'-l\'");
  argv[3]="pascal";
  cloptions clo_pascal(4, argv);
  EXPECT_FALSE(clo_pascal.parse());
  EXPECT_EQ(clo_pascal.m_errmsg, "invalid value \'pascal\' of option \'-l\'");
  argv[3]="r";
  cloptions clo_r(4, argv);
  EXPECT_FALSE(clo_r.parse());
  EXPECT_EQ(clo_r.m_errmsg, "invalid value \'r\' of option \'-l\'");
  argv[3]="rust";
  cloptions clo_rust(4, argv);
  EXPECT_FALSE(clo_rust.parse());
  EXPECT_EQ(clo_rust.m_errmsg, "invalid value \'rust\' of option \'-l\'");
}

TEST(CommandLineLanguage, CLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "C"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, PLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "P"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langPascal);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, PascalValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "Pascal"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langPascal);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, RLetter) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "R"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langRust);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, RustValue) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-l", "Rust"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langRust);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineLanguage, AssemblyAliases) {
  const char *aliases[] = {"A", "Asm"};
  for (const char *alias : aliases) {
    SCOPED_TRACE(alias);
    const char *argv[] = {"program", "test1.bin", "-l", alias};
    cloptions options(4, argv);
    ASSERT_TRUE(options.parse());
    EXPECT_EQ(options.get_options().lang, langAsm);
  }
}

TEST(CommandLineOutputFile, WithoutValue) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "-o"};
  cloptions clo(3, argv);
  EXPECT_FALSE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "no value for option \'-o\'");
}

TEST(CommandLineOutputFile, FilenameGiven) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-o", "outfile.txt"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, "outfile.txt");
}

TEST(CommandLineArrayName, WithoutValue) {
  static const char *argv[3] = {"program", "clopts_gtest.cpp", "-n"};
  cloptions clo(3, argv);
  EXPECT_FALSE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "no value for option \'-n\'");
}

TEST(CommandLineArrayName, NameGiven) {
  static const char *argv[4] = {"program", "clopts_gtest.cpp", "-n", "test_array"};
  cloptions clo(4, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, "test_array");
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineCombined, OptionTooLong) {
  static const char *argv[6] = {"program", "clopts_gtest.cpp", "-t", "w", "-language", "Pascal"};
  cloptions clo(6, argv);
  EXPECT_FALSE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "invalid option \'-language\'");
}

TEST(CommandLineCombined, WrongLetter) {
  static const char *argv[6] = {"program", "clopts_gtest.cpp", "-t", "w", "-q", "qval"};
  cloptions clo(6, argv);
  EXPECT_FALSE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "invalid option \'-q\'");
}

TEST(CommandLineCombined, TypeAndWidth) {
  static const char *argv[6] = {"program", "clopts_gtest.cpp", "-t", "w", "-w", "12"};
  cloptions clo(6, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "");
  EXPECT_EQ(clo.m_opt.input_files.size(), 1);
  EXPECT_EQ(clo.m_opt.valt, vtWord);
  EXPECT_EQ(clo.m_opt.width, 12);
  EXPECT_STREQ(clo.m_opt.name, nullptr);
  EXPECT_EQ(clo.m_opt.lang, langC);
  EXPECT_STREQ(clo.m_opt.output_file, nullptr);
}

TEST(CommandLineCombined, LanguageAndOutputAndArrayAndTwoInputFiles) {
  static const char *argv[9] = {"program", "clopts_gtest.cpp", "-l", "P", "-o", "12", "-n", "x", "../bin2arr.hpp"};
  cloptions clo(9, argv);
  EXPECT_TRUE(clo.parse());
  EXPECT_EQ(clo.m_errmsg, "");
  EXPECT_EQ(clo.m_opt.input_files.size(), 2);
  EXPECT_EQ(clo.m_opt.valt, vtByte);
  EXPECT_EQ(clo.m_opt.width, 16);
  EXPECT_STREQ(clo.m_opt.name, "x");
  EXPECT_EQ(clo.m_opt.lang, langPascal);
  EXPECT_STREQ(clo.m_opt.output_file, "12");
}
