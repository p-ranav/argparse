#include <any>
#include <cassert>
#include <string>
#include <vector>
import argparse;
int main() {
  argparse::ArgumentParser program("numbers");
  program.add_argument("--decimal").scan<'i', int>();
  program.add_argument("--hex").scan<'x', unsigned>();
  program.add_argument("--floating").scan<'g', double>();
  program.parse_args(
      {"numbers", "--decimal", "42", "--hex", "ff", "--floating", "1.5"});
  assert(program.get<int>("--decimal") == 42);
  assert(program.get<unsigned>("--hex") == 255);
  assert(program.get<double>("--floating") == 1.5);
}
