#ifdef WITH_MODULE
import argparse;
#else
#include <argparse/argparse.hpp>
#endif
#include <doctest.hpp>

#include <string>
#include <vector>

using doctest::test_suite;

TEST_CASE("Simplest .append" * test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--dir").append();
  program.parse_args({"test", "--dir", "./Docs"});
  std::string result{program.get("--dir")};
  REQUIRE(result == "./Docs");
}

TEST_CASE("Two parameter .append" * test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--dir").append();
  program.parse_args({"test", "--dir", "./Docs", "--dir", "./Src"});
  auto result{program.get<std::vector<std::string>>("--dir")};
  REQUIRE(result.at(0) == "./Docs");
  REQUIRE(result.at(1) == "./Src");
}

TEST_CASE("Two int .append" * test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--factor").append().scan<'i', int>();
  program.parse_args({"test", "--factor", "2", "--factor", "5"});
  auto result{program.get<std::vector<int>>("--factor")};
  REQUIRE(result.at(0) == 2);
  REQUIRE(result.at(1) == 5);
}

TEST_CASE("Default value with .append" * test_suite("append")) {
  std::vector<std::string> expected{"./Src", "./Imgs"};

  argparse::ArgumentParser program("test");
  program.add_argument("--dir").default_value(expected).append();
  program.parse_args({"test"});
  auto result{program.get<std::vector<std::string>>("--dir")};
  REQUIRE(result == expected);
}

TEST_CASE("Append with nargs(2) groups values by occurrence" *
          test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--pair").nargs(2).append();
  program.parse_args({"test", "--pair", "1", "2", "--pair", "3", "4"});

  auto result{program.get<std::vector<std::vector<std::string>>>("--pair")};
  REQUIRE(result ==
          std::vector<std::vector<std::string>>{{"1", "2"}, {"3", "4"}});

  auto flat{program.get<std::vector<std::string>>("--pair")};
  REQUIRE(flat == std::vector<std::string>{"1", "2", "3", "4"});
}

TEST_CASE("Append with variable nargs groups values by occurrence" *
          test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--pair").nargs(1, 2).append();
  program.parse_args({"test", "--pair", "1", "--pair", "2", "3"});

  auto result{program.present<std::vector<std::vector<std::string>>>("--pair")};
  REQUIRE(result.has_value());
  REQUIRE(result.value() ==
          std::vector<std::vector<std::string>>{{"1"}, {"2", "3"}});
}

TEST_CASE("Append with nargs(2) and scan groups converted values" *
          test_suite("append")) {
  argparse::ArgumentParser program("test");
  program.add_argument("--pair").nargs(2).append().scan<'i', int>();
  program.parse_args({"test", "--pair", "1", "2", "--pair", "3", "4"});

  auto result{program.get<std::vector<std::vector<int>>>("--pair")};
  REQUIRE(result == std::vector<std::vector<int>>{{1, 2}, {3, 4}});
}
