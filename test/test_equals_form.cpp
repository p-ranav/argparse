#ifdef WITH_MODULE
import argparse;
#else
#include <argparse/argparse.hpp>
#endif
#include <doctest.hpp>

#include <iostream>
#include <string>
#include <vector>

using doctest::test_suite;

TEST_CASE("Basic --value=value" * test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long");
  parser.parse_args({"test", "--long=value"});
  std::string result{parser.get("--long")};
  REQUIRE(result == "value");
}

TEST_CASE("Fallback = in regular option name" * test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long=mislead");
  parser.parse_args({"test", "--long=mislead", "value"});
  std::string result{parser.get("--long=mislead")};
  REQUIRE(result == "value");
}

TEST_CASE("Duplicate =-named and standard" * test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long=mislead");
  parser.add_argument("--long").default_value(std::string{"NO_VALUE"});
  parser.parse_args({"test", "--long=mislead", "value"});
  std::string result{parser.get("--long=mislead")};
  REQUIRE(result == "value");
  std::string result2{parser.get("--long")};
  REQUIRE(result2 == "NO_VALUE");
}

TEST_CASE("Basic --value=value with nargs(2)" * test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long").nargs(2);
  parser.parse_args({"test", "--long=value1", "value2"});
  REQUIRE((parser.get<std::vector<std::string>>("--long") ==
           std::vector<std::string>{"value1", "value2"}));
}

TEST_CASE("--value=value where the value starts with a prefix char" *
          test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long");
  parser.add_argument("--other").flag();

  SUBCASE("single dash") {
    parser.parse_args({"test", "--long=-value", "--other"});
    REQUIRE(parser.get("--long") == "-value");
    REQUIRE(parser.get<bool>("--other") == true);
  }

  SUBCASE("name of another argument") {
    parser.parse_args({"test", "--long=--other"});
    REQUIRE(parser.get("--long") == "--other");
    REQUIRE(parser.get<bool>("--other") == false);
  }

  SUBCASE("two dashes only") {
    parser.parse_args({"test", "--long=--", "--other"});
    REQUIRE(parser.get("--long") == "--");
    REQUIRE(parser.get<bool>("--other") == true);
  }

  SUBCASE("parse_known_args") {
    auto unknown = parser.parse_known_args({"test", "--long=-value", "-x"});
    REQUIRE(parser.get("--long") == "-value");
    REQUIRE(unknown == std::vector<std::string>{"-x"});
  }
}

TEST_CASE("A separate value starting with a prefix char is still rejected" *
          test_suite("equals_form")) {
  argparse::ArgumentParser parser("test");
  parser.add_argument("--long");
  REQUIRE_THROWS_WITH_AS(parser.parse_args({"test", "--long", "-value"}),
                         "Too few arguments for '--long'.",
                         std::runtime_error);
}
