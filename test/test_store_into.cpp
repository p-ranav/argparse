#ifdef WITH_MODULE
import argparse;
#else
#include <argparse/argparse.hpp>
#endif
#include <cstdint>
#include <doctest.hpp>

using doctest::test_suite;

TEST_CASE("Test store_into(bool), flag not specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  bool flag;
  program.add_argument("--flag").store_into(flag);

  program.parse_args({"./test.exe"});
  REQUIRE(flag == false);
}

TEST_CASE("Test store_into(bool), flag specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  bool flag;
  program.add_argument("--flag").store_into(flag);

  program.parse_args({"./test.exe", "--flag"});
  REQUIRE(flag == true);
}

// int cases

TEST_CASE("Test store_into(int), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  int res = -1;
  program.add_argument("--int-opt").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == -1);
}

TEST_CASE("Test store_into(int), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  int res = -1;
  program.add_argument("--int-opt").default_value(3).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == 3);
}

TEST_CASE("Test store_into(int), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  int res = -1;
  program.add_argument("--int-opt").default_value(3).store_into(res);

  program.parse_args({"./test.exe", "--int-opt", "5"});
  REQUIRE(res == 5);
}

// integral cases

TEST_CASE("Test store_into(uint8_t), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  uint8_t res = 55;
  program.add_argument("--int-opt").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == 55);
}

TEST_CASE("Test store_into(uint8_t), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  uint8_t res = 55;
  program.add_argument("--int-opt").default_value((uint8_t)3).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == 3);
}

TEST_CASE("Test store_into(uint8_t), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  uint8_t res = 55;
  program.add_argument("--int-opt").default_value((uint8_t)3).store_into(res);

  program.parse_args({"./test.exe", "--int-opt", "5"});
  REQUIRE(res == 5);
}

// Double cases

TEST_CASE("Test store_into(double), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  double res = -1;
  program.add_argument("--double-opt").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == -1);
}

TEST_CASE("Test store_into(double), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  double res = -1;
  program.add_argument("--double-opt").default_value(3.5).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == 3.5);
}

TEST_CASE("Test store_into(double), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  double res = -1;
  program.add_argument("--double-opt").default_value(3.5).store_into(res);

  program.parse_args({"./test.exe", "--double-opt", "5.5"});
  REQUIRE(res == 5.5);
}

// Float cases

TEST_CASE("Test store_into(float), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  float res = -1.0f;
  program.add_argument("--float-opt").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == -1.0f);
}

TEST_CASE("Test store_into(float), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  float res = -1.0f;
  program.add_argument("--float-opt").default_value(3.5f).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == 3.5f);
}

TEST_CASE("Test store_into(float), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  float res = -1.0f;
  program.add_argument("--float-opt").default_value(3.5f).store_into(res);

  program.parse_args({"./test.exe", "--float-opt", "5.5"});
  REQUIRE(res == 5.5f);
}

TEST_CASE("Test store_into(string), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::string res = "init";
  program.add_argument("--str-opt").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == "init");
}

TEST_CASE("Test store_into(string), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::string res;
  program.add_argument("--str-opt").default_value("default").store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == "default");
}

TEST_CASE("Test store_into(string), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::string res;
  program.add_argument("--str-opt").default_value("default").store_into(res);

  program.parse_args({"./test.exe", "--str-opt", "foo"});
  REQUIRE(res == "foo");
}

TEST_CASE("Test store_into(vector of string), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<std::string> res;
  program.add_argument("--strvector-opt").append().store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == std::vector<std::string>{});
}

TEST_CASE("Test store_into(vector of string), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<std::string> res;
  program.add_argument("--strvector-opt").append().default_value(
      std::vector<std::string>{"a", "b"}).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == std::vector<std::string>{"a", "b"});
}

TEST_CASE("Test store_into(vector of string), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<std::string> res;
  program.add_argument("--strvector-opt").append().default_value(
      std::vector<std::string>{"a", "b"}).store_into(res);

  program.parse_args({"./test.exe", "--strvector-opt", "foo", "--strvector-opt", "bar"});
  REQUIRE(res == std::vector<std::string>{"foo", "bar"});
}

TEST_CASE("Test store_into(vector of string), default value, multi valued, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<std::string> res;
  program.add_argument("--strvector-opt").nargs(2).default_value(
      std::vector<std::string>{"a", "b"}).store_into(res);

  program.parse_args({"./test.exe", "--strvector-opt", "foo", "bar"});
  REQUIRE(res == std::vector<std::string>{"foo", "bar"});
}

TEST_CASE("Test store_into(vector of int), no default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> res;
  program.add_argument("--intvector-opt").append().store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == std::vector<int>{});
}

TEST_CASE("Test store_into(vector of int), default value, non specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> res;
  program.add_argument("--intvector-opt").append().default_value(
      std::vector<int>{1, 2}).store_into(res);

  program.parse_args({"./test.exe"});
  REQUIRE(res == std::vector<int>{1, 2});
}

TEST_CASE("Test store_into(vector of int), default value, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> res;
  program.add_argument("--intvector-opt").append().default_value(
      std::vector<int>{1, 2}).store_into(res);

  program.parse_args({"./test.exe", "--intvector-opt", "3", "--intvector-opt", "4"});
  REQUIRE(res == std::vector<int>{3, 4});
}

TEST_CASE("Test store_into(vector of int), default value, multi valued, specified" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> res;
  program.add_argument("--intvector-opt").nargs(2).default_value(
      std::vector<int>{1, 2}).store_into(res);

  program.parse_args({"./test.exe", "--intvector-opt", "3", "4"});
  REQUIRE(res == std::vector<int>{3, 4});
}

TEST_CASE("Test store_into(set of int), default value, multi valued, specified" *
          test_suite("store_into")) {

  {
    argparse::ArgumentParser program("test");
    std::set<int> res;
    program.add_argument("--intset-opt").nargs(2).default_value(
                                                        std::set<int>{1, 2}).store_into(res);

    program.parse_args({"./test.exe", "--intset-opt", "3", "4"});
    REQUIRE(res == std::set<int>{3, 4});
  }

  {
    argparse::ArgumentParser program("test");
    std::set<int> res;
    program.add_argument("--intset-opt").nargs(2).default_value(
                                                     std::set<int>{1, 2}).store_into(res);
    program.parse_args({"./test.exe"});
    REQUIRE(res == std::set<int>{1, 2});
  }
}

TEST_CASE("Test store_into(set of string), default value, multi valued, specified" *
          test_suite("store_into")) {

  {
    argparse::ArgumentParser program("test");
    std::set<std::string> res;
    program.add_argument("--stringset-opt").nargs(2).default_value(
                                                        std::set<std::string>{"1", "2"}).store_into(res);

    program.parse_args({"./test.exe", "--stringset-opt", "3", "4"});
    REQUIRE(res == std::set<std::string>{"3", "4"});
  }

  {
    argparse::ArgumentParser program("test");
    std::set<std::string> res;
    program.add_argument("--stringset-opt").nargs(2).default_value(
                                                        std::set<std::string>{"1", "2"}).store_into(res);
    program.parse_args({"./test.exe"});
    REQUIRE(res == std::set<std::string>{"1", "2"});
  }
}

TEST_CASE("Test store_into(int) still works with a custom action" *
          test_suite("store_into")) {

  GIVEN("an argument with store_into followed by a custom action ") {
    argparse::ArgumentParser program("test");
    int res;
    std::string string_res;
    program.add_argument("--int").store_into(res).action([&](const auto &s) {string_res.append(s);});

    WHEN("the argument is parsed") {
    program.parse_args({"./test.exe", "--int", "3"});
      THEN("the value is stored and the action was executed") {
        REQUIRE(res == 3);
        REQUIRE(string_res == "3");
      }
    }
  }

  GIVEN("an argument with a custom action followed by store_into")
  {
    argparse::ArgumentParser program("test");
    int res;
    std::string string_res;
    program.add_argument("--int").action([&](const auto &s) {string_res.append(s);}).store_into(res);

    WHEN("the argument is parsed") {
    program.parse_args({"./test.exe", "--int", "3"});
      THEN("the value is stored and the action was executed") {
        REQUIRE(res == 3);
        REQUIRE(string_res == "3");
      }
    }
  }
}


TEST_CASE("Repeating an option replaces all stored values together" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<std::string> files;
  std::set<int> ports;
  program.add_argument("--files", "-f")
      .nargs(argparse::nargs_pattern::at_least_one)
      .store_into(files);
  program.add_argument("--ports").nargs(2).store_into(ports);

  program.parse_args({"test", "--files", "a", "--ports", "1", "2",
                      "-f", "b", "c", "--ports", "3", "4"});

  REQUIRE(files == std::vector<std::string>{"b", "c"});
  REQUIRE(ports == std::set<int>{3, 4});
}

TEST_CASE("Inherited container options use the parsing argument's append mode" *
          test_suite("store_into")) {
  argparse::ArgumentParser parent("parent", "1", argparse::default_arguments::none);
  std::vector<int> values;
  parent.add_argument("--value").store_into(values);
  argparse::ArgumentParser program("test");
  program.add_parents(parent);
  program["--value"].append();

  program.parse_known_args({"test", "--value", "1", "--value", "2"});

  REQUIRE(values == std::vector<int>{1, 2});
  REQUIRE_FALSE(parent.is_used("--value"));
}

TEST_CASE("Repeating a stored option can replace the values with an empty group" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::set<std::string> names;
  program.add_argument("--name").nargs(argparse::nargs_pattern::any).store_into(names);

  program.parse_known_args({"test", "--name", "one", "two", "--name"});

  REQUIRE(names.empty());
  REQUIRE(program.is_used("--name"));
}

TEST_CASE("Container storage respects action order" * test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> values{9};
  auto &opt = program.add_argument("--value");
  opt.action([&](const std::string &s) {
       REQUIRE(values == std::vector<int>{9});
       if (s == "reject") {
         throw std::runtime_error("rejected");
       }
     })
      .store_into(values)
      .action([&](const std::string &) {
        REQUIRE(opt.is_used());
        REQUIRE(values == std::vector<int>{1});
      });

  SUBCASE("rejected before storage") {
    REQUIRE_THROWS_WITH(program.parse_args({"test", "--value", "reject"}), "rejected");
    REQUIRE(values == std::vector<int>{9});
  }
  SUBCASE("accepted") { program.parse_args({"test", "--value", "1"}); }
}

TEST_CASE("An empty replacement restores the bound default" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> values;
  program.add_argument("--value")
      .nargs(2)
      .default_value(std::vector<int>{9})
      .store_into(values);

  program.parse_args({"test", "--value", "1", "2", "--value"});

  REQUIRE(values == std::vector<int>{9});
  REQUIRE(values == program.get<std::vector<int>>("--value"));
}

TEST_CASE("A trailing empty group uses the default declared before nargs" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> ports;
  auto &option = program.add_argument("--ports")
                     .default_value(std::vector<int>{443})
                     .nargs(2)
                     .store_into(ports);

  SUBCASE("replace") {
    program.parse_args({"test", "--ports", "80", "8080", "--ports"});
    REQUIRE(ports == program.get<std::vector<int>>("--ports"));
    REQUIRE(ports == std::vector<int>{443});
  }
  SUBCASE("append") {
    option.append();
    program.parse_args({"test", "--ports", "80", "8080", "--ports"});
    REQUIRE(ports == std::vector<int>{80, 8080});
  }
}

TEST_CASE("An empty replacement resets mixed bindings without a bad cast" *
          test_suite("store_into")) {
  argparse::ArgumentParser program("test");
  std::vector<int> ports;
  std::set<int> unique_ports;
  program.add_argument("--ports")
      .store_into(ports)
      .store_into(unique_ports)
      .default_value(std::vector<int>{443})
      .nargs(2);

  program.parse_args({"test", "--ports", "80", "81", "--ports"});
  REQUIRE(ports == std::vector<int>{443});
  REQUIRE(unique_ports.empty());
}
