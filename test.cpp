#include <iostream>

using namespace std;

class A {
public:
  const char *foo(int x) { return "int"; };
  const char *foo(bool x) { return "bool"; };
};

typedef enum test_e {val1} MYTYPE;

class B : public A {
public:
  using A::foo;
  const char *foo(MYTYPE x) { return "MYTYPE"; }
};

int main(void)
{
  B t;
  cout << t.foo(1) << endl;
  cout << t.foo(true) << endl;
  return 0;
}
