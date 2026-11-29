// SPDX-License-Identifier: GPL-3.0-or-later
// Copyright (c) 2020–2022 Jauhen Leskavetz

#include "../bin2arr.hpp"
#include "bin2arr_test.hpp"

static unsigned char testbuf[256];

void test_default_options(void)
{
  static const char *argv[2] = {"program", "test1.bin"};
  cloptions clo(2, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_default_options\' cancelled" << endl;
    return;
  }

  STARTTEST("C");
    clo.m_opt.lang=langC;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "129", "array_size()");
    EXPECT(gen.value_type_str(), "BYTE", "value_type_str()");
  ENDTEST;
  
  STARTTEST("Pascal");
    clo.m_opt.lang=langPascal;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..128", "array_size()");
    EXPECT(gen.value_type_str(), "Byte", "value_type_str()");
  ENDTEST;
  
  STARTTEST("Rust");
    clo.m_opt.lang=langRust;
    rust_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "129", "array_size()");
    EXPECT(gen.value_type_str(), "u8", "value_type_str()");
  ENDTEST;

  STARTTEST("Asm");
    clo.m_opt.lang=langAsm;
    asm_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "", "array_size()");
    EXPECT(gen.value_type_str(), "BYTE", "value_type_str()");
  ENDTEST;
}

void test_create_generator(void)
{
  static const char *argv[4] = {"program", "test1.bin", "-l", "C"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_create_generator\' cancelled" << endl;
    return;
  }
  
  STARTTEST("create c_generator");
    clo.m_opt.lang=langC;
    lang_generator *gen = lang_generator::create_langgen(clo.m_opt);
    // проверим, что это действительно c_generator
    EXPECT_NOTNULL(gen, "create_langgen()");
    if (gen) {
      EXPECT(gen->array_size(129), "129", "array_size()");
      EXPECT(gen->value_type_str(), "BYTE", "value_type_str()");
      delete gen;
    }
  ENDTEST;
  
  STARTTEST("create pascal_generator");
    clo.m_opt.lang=langPascal;
    lang_generator *gen = lang_generator::create_langgen(clo.m_opt);
    // проверим, что это действительно pascal_generator
    EXPECT_NOTNULL(gen, "create_langgen()");
    if (gen) {
      EXPECT(gen->array_size(129), "0..128", "array_size()");
      EXPECT(gen->value_type_str(), "Byte", "value_type_str()");
      delete gen;
    }
  ENDTEST;
  
  STARTTEST("create rust_generator");
    clo.m_opt.lang=langRust;
    lang_generator *gen = lang_generator::create_langgen(clo.m_opt);
    // проверим, что это действительно Rust_generator
    EXPECT_NOTNULL(gen, "create_langgen()");
    if (gen) {
      EXPECT(gen->array_size(129), "129", "array_size()");
      EXPECT(gen->value_type_str(), "u8", "value_type_str()");
      delete gen;
    }
  ENDTEST;
  
  STARTTEST("create asm_generator");
    clo.m_opt.lang=langAsm;
    lang_generator *gen = lang_generator::create_langgen(clo.m_opt);
    EXPECT_NOTNULL(gen, "create_langgen()");
    if (gen) {
      EXPECT(gen->array_size(129), "", "array_size()");
      EXPECT(gen->value_type_str(), "BYTE", "value_type_str()");
      delete gen;
    }
  ENDTEST;

  STARTTEST("try to create generator for unknown language");
    clo.m_opt.lang=(LANGUAGE)-1;
    lang_generator *gen = lang_generator::create_langgen(clo.m_opt);
    // проверим, что ничего не создано
    EXPECT_NULL(gen, "create_langgen()");
    if (gen) delete gen;
  ENDTEST;
  
}

void test_value_type(void)
{
  string testfile("test1.bin");
  static const char *argv[4] = {"program", "test1.bin", "-t", "b"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_value_type\' cancelled" << endl;
    return;
  }
  
  STARTTEST("C/word");
    clo.m_opt.lang=langC;
    clo.m_opt.valt=vtWord;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "65", "array_size()");
    EXPECT(gen.value_type_str(), "WORD", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "WORD test1_bin[128] = { // file: test1.bin", "first_line()");
    EXPECT(gen.last_line().c_str(), "};", "last_line()");
  ENDTEST;
  
  STARTTEST("C/dword");
    clo.m_opt.lang=langC;
    clo.m_opt.valt=vtDword;
    c_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "33", "array_size()");
    EXPECT(gen.value_type_str(), "DWORD", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "DWORD test1_bin[64] = { // file: test1.bin", "first_line()");
    EXPECT(gen.last_line().c_str(), "};", "last_line()");
  ENDTEST;
  
  STARTTEST("Pascal/word");
    clo.m_opt.lang=langPascal;
    clo.m_opt.valt=vtWord;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..64", "array_size()");
    EXPECT(gen.value_type_str(), "Word", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "test1_bin: array[0..127] of Word = ( { file: test1.bin }", "first_line()");
    EXPECT(gen.last_line().c_str(), ");", "last_line()");
  ENDTEST;
 
  STARTTEST("Pascal/dword");
    clo.m_opt.lang=langPascal;
    clo.m_opt.valt=vtDword;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "0..32", "array_size()");
    EXPECT(gen.value_type_str(), "Dword", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "test1_bin: array[0..63] of Dword = ( { file: test1.bin }", "first_line()");
    EXPECT(gen.last_line().c_str(), ");", "last_line()");
  ENDTEST;

  STARTTEST("Rust/word");
    clo.m_opt.lang=langRust;
    clo.m_opt.valt=vtWord;
    rust_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "65", "array_size()");
    EXPECT(gen.value_type_str(), "u16", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "let test1_bin: [u16; 128] = [ // file: test1.bin", "first_line()");
    EXPECT(gen.last_line().c_str(), "];", "last_line()");
  ENDTEST;
  
  STARTTEST("Rust/dword");
    clo.m_opt.lang=langRust;
    clo.m_opt.valt=vtDword;
    rust_generator gen(clo.m_opt);
    EXPECT(gen.array_size(129), "33", "array_size()");
    EXPECT(gen.value_type_str(), "u32", "value_type_str()");
    EXPECT(gen.first_line(testfile, 1).c_str(), "let test1_bin: [u32; 64] = [ // file: test1.bin", "first_line()");
    EXPECT(gen.last_line().c_str(), "];", "last_line()");
  ENDTEST;

  STARTTEST("Asm/word");
    clo.m_opt.lang=langAsm;
    clo.m_opt.valt=vtWord;
    clo.m_opt.width=2;
    asm_generator gen(clo.m_opt);
    unsigned char data[] = {0xab, 0xcd, 0xef, 0x89, 0xfe};
    unsigned int ofs = 0;
    EXPECT(gen.value_type_str(), "WORD", "value_type_str()");
    EXPECT(gen.data_line(data, sizeof(data), ofs).c_str(), "  DW 0cdabh,089efh", "data_line()");
    EXPECT(gen.data_line(data, sizeof(data), ofs).c_str(), "  DW 000feh", "data_line()");
  ENDTEST;

  STARTTEST("Asm/dword");
    clo.m_opt.lang=langAsm;
    clo.m_opt.valt=vtDword;
    clo.m_opt.width=2;
    asm_generator gen(clo.m_opt);
    unsigned char data[] = {0xab, 0xcd, 0xef, 0x89, 0xfe};
    unsigned int ofs = 0;
    EXPECT(gen.value_type_str(), "DWORD", "value_type_str()");
    EXPECT(gen.data_line(data, sizeof(data), ofs).c_str(), "  DD 089efcdabh,0000000feh", "data_line()");
  ENDTEST;
}

void test_array_name(void)
{
  string testfile("test1.bin");
  string testfile2("1test.bin");
  static const char *argv[4] = {"program", "test1.bin", "-n", "myarray"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_value_type\' cancelled" << endl;
    return;
  }
  
  STARTTEST("array name specified");
    c_generator gen(clo.m_opt);
    EXPECT(gen.name(testfile, -1), "myarray", "name(), not numbered(-1)");
    EXPECT(gen.name(testfile, 0), "myarray", "name(), not numbered(0)");
    EXPECT(gen.name(testfile, 18), "myarray_18", "name(), numbered");
  ENDTEST;
  
  STARTTEST("array name not specified");
    clo.m_opt.name = nullptr;
    pascal_generator gen(clo.m_opt);
    EXPECT(gen.m_opt.name, nullptr, "options.name");
    EXPECT(gen.name(testfile, -1), "test1_bin", "name(), not numbered(-1)");
    EXPECT(gen.name(testfile, 0), "test1_bin", "name(), not numbered(0)");
    EXPECT(gen.name(testfile, 18), "test1_bin", "name(), numbered");
    testfile2 = "1test.bin";
    EXPECT(gen.name(testfile2, 0), "_1test_bin", "name(\"1test.bin\", 0)");
    testfile2 = "-test.bin";
    EXPECT(gen.name(testfile2, 0), "__test_bin", "name(\"-test.bin\", 0)");
  ENDTEST;
}

void test_generate(void)
{
  string testfile("test1.bin");
  static const char *argv[4] = {"program", "test1.bin", "-n", "myarray"};
  cloptions clo(4, argv);
  if (!clo.parse()) {
    cerr << "clo.parse() failed. test \'test_value_type\' cancelled" << endl;
    return;
  }

  STARTTEST("generate C array");
    vector<string> text;
    const char *expected[] = {
      "BYTE myarray[256] = { // file: test1.bin",
      "  0x10,0x20,0x30,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0xb0,0xc0,0xd0,0xe0,0xf0,0x00,",
      "  0x11,0x21,0x31,0x41,0x51,0x61,0x71,0x81,0x91,0xa1,0xb1,0xc1,0xd1,0xe1,0xf1,0x01,",
      "  0x12,0x22,0x32,0x42,0x52,0x62,0x72,0x82,0x92,0xa2,0xb2,0xc2,0xd2,0xe2,0xf2,0x02,",
      "  0x13,0x23,0x33,0x43,0x53,0x63,0x73,0x83,0x93,0xa3,0xb3,0xc3,0xd3,0xe3,0xf3,0x03,",
      "  0x14,0x24,0x34,0x44,0x54,0x64,0x74,0x84,0x94,0xa4,0xb4,0xc4,0xd4,0xe4,0xf4,0x04,",
      "  0x15,0x25,0x35,0x45,0x55,0x65,0x75,0x85,0x95,0xa5,0xb5,0xc5,0xd5,0xe5,0xf5,0x05,",
      "  0x16,0x26,0x36,0x46,0x56,0x66,0x76,0x86,0x96,0xa6,0xb6,0xc6,0xd6,0xe6,0xf6,0x06,",
      "  0x17,0x27,0x37,0x47,0x57,0x67,0x77,0x87,0x97,0xa7,0xb7,0xc7,0xd7,0xe7,0xf7,0x07,",
      "  0x18,0x28,0x38,0x48,0x58,0x68,0x78,0x88,0x98,0xa8,0xb8,0xc8,0xd8,0xe8,0xf8,0x08,",
      "  0x19,0x29,0x39,0x49,0x59,0x69,0x79,0x89,0x99,0xa9,0xb9,0xc9,0xd9,0xe9,0xf9,0x09,",
      "  0x1a,0x2a,0x3a,0x4a,0x5a,0x6a,0x7a,0x8a,0x9a,0xaa,0xba,0xca,0xda,0xea,0xfa,0x0a,",
      "  0x1b,0x2b,0x3b,0x4b,0x5b,0x6b,0x7b,0x8b,0x9b,0xab,0xbb,0xcb,0xdb,0xeb,0xfb,0x0b,",
      "  0x1c,0x2c,0x3c,0x4c,0x5c,0x6c,0x7c,0x8c,0x9c,0xac,0xbc,0xcc,0xdc,0xec,0xfc,0x0c,",
      "  0x1d,0x2d,0x3d,0x4d,0x5d,0x6d,0x7d,0x8d,0x9d,0xad,0xbd,0xcd,0xdd,0xed,0xfd,0x0d,",
      "  0x1e,0x2e,0x3e,0x4e,0x5e,0x6e,0x7e,0x8e,0x9e,0xae,0xbe,0xce,0xde,0xee,0xfe,0x0e,",
      "  0x1f,0x2f,0x3f,0x4f,0x5f,0x6f,0x7f,0x8f,0x9f,0xaf,0xbf,0xcf,0xdf,0xef,0xff,0x0f",
      "};",
      nullptr
    };
    clo.m_opt.lang=langC;
    c_generator gen(clo.m_opt);
    gen.generate(text, testfile, 0);
    EXPECT_STRINGS(text, expected, "generate()");
  ENDTEST;
  
  STARTTEST("generate Pascal array");
    vector<string> text;
    const char *expected[] = {
      "myarray: array[0..255] of Byte = ( { file: test1.bin }",
      "  $10,$20,$30,$40,$50,$60,$70,$80,$90,$a0,$b0,$c0,$d0,$e0,$f0,$00,",
      "  $11,$21,$31,$41,$51,$61,$71,$81,$91,$a1,$b1,$c1,$d1,$e1,$f1,$01,",
      "  $12,$22,$32,$42,$52,$62,$72,$82,$92,$a2,$b2,$c2,$d2,$e2,$f2,$02,",
      "  $13,$23,$33,$43,$53,$63,$73,$83,$93,$a3,$b3,$c3,$d3,$e3,$f3,$03,",
      "  $14,$24,$34,$44,$54,$64,$74,$84,$94,$a4,$b4,$c4,$d4,$e4,$f4,$04,",
      "  $15,$25,$35,$45,$55,$65,$75,$85,$95,$a5,$b5,$c5,$d5,$e5,$f5,$05,",
      "  $16,$26,$36,$46,$56,$66,$76,$86,$96,$a6,$b6,$c6,$d6,$e6,$f6,$06,",
      "  $17,$27,$37,$47,$57,$67,$77,$87,$97,$a7,$b7,$c7,$d7,$e7,$f7,$07,",
      "  $18,$28,$38,$48,$58,$68,$78,$88,$98,$a8,$b8,$c8,$d8,$e8,$f8,$08,",
      "  $19,$29,$39,$49,$59,$69,$79,$89,$99,$a9,$b9,$c9,$d9,$e9,$f9,$09,",
      "  $1a,$2a,$3a,$4a,$5a,$6a,$7a,$8a,$9a,$aa,$ba,$ca,$da,$ea,$fa,$0a,",
      "  $1b,$2b,$3b,$4b,$5b,$6b,$7b,$8b,$9b,$ab,$bb,$cb,$db,$eb,$fb,$0b,",
      "  $1c,$2c,$3c,$4c,$5c,$6c,$7c,$8c,$9c,$ac,$bc,$cc,$dc,$ec,$fc,$0c,",
      "  $1d,$2d,$3d,$4d,$5d,$6d,$7d,$8d,$9d,$ad,$bd,$cd,$dd,$ed,$fd,$0d,",
      "  $1e,$2e,$3e,$4e,$5e,$6e,$7e,$8e,$9e,$ae,$be,$ce,$de,$ee,$fe,$0e,",
      "  $1f,$2f,$3f,$4f,$5f,$6f,$7f,$8f,$9f,$af,$bf,$cf,$df,$ef,$ff,$0f",
      ");",
      nullptr
    };
    clo.m_opt.lang=langPascal;
    pascal_generator gen(clo.m_opt);
    gen.generate(text, testfile, 0);
    EXPECT_STRINGS(text, expected, "generate()");
  ENDTEST;

  STARTTEST("generate Rust array");
    vector<string> text;
    const char *expected[] = {
      "let myarray: [u8; 256] = [ // file: test1.bin",
      "  0x10,0x20,0x30,0x40,0x50,0x60,0x70,0x80,0x90,0xa0,0xb0,0xc0,0xd0,0xe0,0xf0,0x00,",
      "  0x11,0x21,0x31,0x41,0x51,0x61,0x71,0x81,0x91,0xa1,0xb1,0xc1,0xd1,0xe1,0xf1,0x01,",
      "  0x12,0x22,0x32,0x42,0x52,0x62,0x72,0x82,0x92,0xa2,0xb2,0xc2,0xd2,0xe2,0xf2,0x02,",
      "  0x13,0x23,0x33,0x43,0x53,0x63,0x73,0x83,0x93,0xa3,0xb3,0xc3,0xd3,0xe3,0xf3,0x03,",
      "  0x14,0x24,0x34,0x44,0x54,0x64,0x74,0x84,0x94,0xa4,0xb4,0xc4,0xd4,0xe4,0xf4,0x04,",
      "  0x15,0x25,0x35,0x45,0x55,0x65,0x75,0x85,0x95,0xa5,0xb5,0xc5,0xd5,0xe5,0xf5,0x05,",
      "  0x16,0x26,0x36,0x46,0x56,0x66,0x76,0x86,0x96,0xa6,0xb6,0xc6,0xd6,0xe6,0xf6,0x06,",
      "  0x17,0x27,0x37,0x47,0x57,0x67,0x77,0x87,0x97,0xa7,0xb7,0xc7,0xd7,0xe7,0xf7,0x07,",
      "  0x18,0x28,0x38,0x48,0x58,0x68,0x78,0x88,0x98,0xa8,0xb8,0xc8,0xd8,0xe8,0xf8,0x08,",
      "  0x19,0x29,0x39,0x49,0x59,0x69,0x79,0x89,0x99,0xa9,0xb9,0xc9,0xd9,0xe9,0xf9,0x09,",
      "  0x1a,0x2a,0x3a,0x4a,0x5a,0x6a,0x7a,0x8a,0x9a,0xaa,0xba,0xca,0xda,0xea,0xfa,0x0a,",
      "  0x1b,0x2b,0x3b,0x4b,0x5b,0x6b,0x7b,0x8b,0x9b,0xab,0xbb,0xcb,0xdb,0xeb,0xfb,0x0b,",
      "  0x1c,0x2c,0x3c,0x4c,0x5c,0x6c,0x7c,0x8c,0x9c,0xac,0xbc,0xcc,0xdc,0xec,0xfc,0x0c,",
      "  0x1d,0x2d,0x3d,0x4d,0x5d,0x6d,0x7d,0x8d,0x9d,0xad,0xbd,0xcd,0xdd,0xed,0xfd,0x0d,",
      "  0x1e,0x2e,0x3e,0x4e,0x5e,0x6e,0x7e,0x8e,0x9e,0xae,0xbe,0xce,0xde,0xee,0xfe,0x0e,",
      "  0x1f,0x2f,0x3f,0x4f,0x5f,0x6f,0x7f,0x8f,0x9f,0xaf,0xbf,0xcf,0xdf,0xef,0xff,0x0f",
      "];",
      nullptr
    };
    clo.m_opt.lang=langRust;
    rust_generator gen(clo.m_opt);
    gen.generate(text, testfile, 0);
    EXPECT_STRINGS(text, expected, "generate()");
  ENDTEST;

  STARTTEST("generate assembly array");
    vector<string> text;
    const char *expected[] = {
      "; file: test1.bin",
      "myarray_2 DB 010h,020h,030h,040h,050h,060h,070h,080h,090h,0a0h,0b0h,0c0h,0d0h,0e0h,0f0h,000h",
      "  DB 011h,021h,031h,041h,051h,061h,071h,081h,091h,0a1h,0b1h,0c1h,0d1h,0e1h,0f1h,001h",
      "  DB 012h,022h,032h,042h,052h,062h,072h,082h,092h,0a2h,0b2h,0c2h,0d2h,0e2h,0f2h,002h",
      "  DB 013h,023h,033h,043h,053h,063h,073h,083h,093h,0a3h,0b3h,0c3h,0d3h,0e3h,0f3h,003h",
      "  DB 014h,024h,034h,044h,054h,064h,074h,084h,094h,0a4h,0b4h,0c4h,0d4h,0e4h,0f4h,004h",
      "  DB 015h,025h,035h,045h,055h,065h,075h,085h,095h,0a5h,0b5h,0c5h,0d5h,0e5h,0f5h,005h",
      "  DB 016h,026h,036h,046h,056h,066h,076h,086h,096h,0a6h,0b6h,0c6h,0d6h,0e6h,0f6h,006h",
      "  DB 017h,027h,037h,047h,057h,067h,077h,087h,097h,0a7h,0b7h,0c7h,0d7h,0e7h,0f7h,007h",
      "  DB 018h,028h,038h,048h,058h,068h,078h,088h,098h,0a8h,0b8h,0c8h,0d8h,0e8h,0f8h,008h",
      "  DB 019h,029h,039h,049h,059h,069h,079h,089h,099h,0a9h,0b9h,0c9h,0d9h,0e9h,0f9h,009h",
      "  DB 01ah,02ah,03ah,04ah,05ah,06ah,07ah,08ah,09ah,0aah,0bah,0cah,0dah,0eah,0fah,00ah",
      "  DB 01bh,02bh,03bh,04bh,05bh,06bh,07bh,08bh,09bh,0abh,0bbh,0cbh,0dbh,0ebh,0fbh,00bh",
      "  DB 01ch,02ch,03ch,04ch,05ch,06ch,07ch,08ch,09ch,0ach,0bch,0cch,0dch,0ech,0fch,00ch",
      "  DB 01dh,02dh,03dh,04dh,05dh,06dh,07dh,08dh,09dh,0adh,0bdh,0cdh,0ddh,0edh,0fdh,00dh",
      "  DB 01eh,02eh,03eh,04eh,05eh,06eh,07eh,08eh,09eh,0aeh,0beh,0ceh,0deh,0eeh,0feh,00eh",
      "  DB 01fh,02fh,03fh,04fh,05fh,06fh,07fh,08fh,09fh,0afh,0bfh,0cfh,0dfh,0efh,0ffh,00fh",
      nullptr
    };
    clo.m_opt.lang=langAsm;
    asm_generator gen(clo.m_opt);
    gen.generate(text, testfile, 2);
    EXPECT_STRINGS(text, expected, "generate()");
  ENDTEST;
}

int main(void)
{
  test_default_options();
  test_create_generator();
  test_value_type();
  test_array_name();
  test_generate();
  return 0;
}
