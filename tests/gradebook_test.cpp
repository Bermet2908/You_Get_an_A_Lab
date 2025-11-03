#include <catch2/catch_test_macros.hpp>
#include <catch2/benchmark/catch_benchmark.hpp>
#include <catch2/benchmark/catch_constructor.hpp>
#include <catch2/generators/catch_generators_range.hpp>
#include "../src/gradebook.hpp"


TEST_CASE("adding one student") {
    Gradebook gb;
    gb.add_student("Bob", "Bobberson", "ABC123");

    std::string rep = gb.report();
    REQUIRE(rep.find("Bobberson,Bob,ABC123") != std::string::npos);
}

TEST_CASE("adding one assignment") {
    Gradebook gb;
    gb.add_assignment("Quiz 1", 100);

    std::string rep = gb.report();
    REQUIRE(rep.find("Quiz_1") != std::string::npos);
}

TEST_CASE("missing grade prints none") {
    Gradebook gb;
    gb.add_student("Sam", "Sammerson", "DEF456");
    gb.add_assignment("Quiz 1", 100);

    std::string rep = gb.report();
    REQUIRE(rep.find("none") != std::string::npos);
}

TEST_CASE("entering grade by name") {
    Gradebook gb;
    gb.add_student("Jess", "Jesserson", "HIJ789");
    gb.add_assignment("Lab 1", 50);

    bool ok = gb.enter_grade("Jess Jesserson", "Lab 1", 49);
    REQUIRE(ok == true);

    std::string rep = gb.report();
    REQUIRE(rep.find("49") != std::string::npos);
}

TEST_CASE("entering grade for unknown student fails") {
    Gradebook gb;
    gb.add_assignment("Quiz 1", 100);

    bool ok = gb.enter_grade("Unknown Person", "Quiz 1", 90);
    REQUIRE(ok == false);
}

TEST_CASE("entering grade for unknown assignment fails") {
    Gradebook gb;
    gb.add_student("Bob", "Bobberson", "ABC123");

    bool ok = gb.enter_grade("Bob Bobberson", "Midterm", 80);
    REQUIRE(ok == false);
}

TEST_CASE("entering grade larger than max fails") {
    Gradebook gb;
    gb.add_student("Bob", "Bobberson", "ABC123");
    gb.add_assignment("Quiz 1", 100);

    bool ok = gb.enter_grade("Bob Bobberson", "Quiz 1", 150);
    REQUIRE(ok == false);
}



