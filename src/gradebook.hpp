#pragma once
#include <string>
#include <vector>
#include <map>
#include "student.hpp"
#include "Assignment.hpp"

class Gradebook {
private:
    Student* find_student_by_full_name(const std::string& full_name);
    const Assignment* find_assignment(const std::string& name) const;

    std::vector<Student> students_;
    std::vector<Assignment> assignments_;

    std::map<std::string, std::map<std::string, int>> grades_;

public:
    void add_student(const std::string& first, const std::string& last, const std::string& id);
    void add_assignment(const std::string& name, int max_points);
    bool enter_grade(const std::string& full_name, const std::string& assignment_name, int points);

    std::string report() const;
};


