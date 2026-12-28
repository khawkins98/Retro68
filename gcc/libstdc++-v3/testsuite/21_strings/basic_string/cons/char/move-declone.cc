// { dg-do link { target c++20 } }
// { dg-options "-Os" }

#include <string>
#include <utility>

// Out-of-line calls must use an available constructor ABI entry point,
// including on targets without COMDAT groups.
__attribute__((noinline)) std::string
transfer(std::string&& input)
{
  return std::string(std::move(input));
}

int
main(int argc, char** argv)
{
  std::string source(argc > 1 ? argv[1] : "a string beyond the small buffer");
  std::string result = transfer(std::move(source));
  return result.empty();
}
