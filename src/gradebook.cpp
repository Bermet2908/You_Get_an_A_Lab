#include "gradebook.hpp"
#include <sstream>

void Gradebook::add_student(const std::string& first, const std::string& last, const std::string& id) {
    students_.emplace_back(first, last, id);
}

void Gradebook::add_assignment(const std::string& name, int max_points) {
    assignments_.emplace_back(name, max_points);
}

Student* Gradebook::find_student_by_full_name(const std::string& full_name) {
    for (auto& s : students_) {
        std::string combined = s.first_name() + " " + s.last_name();
        if (combined == full_name) {
            return &s;
        }
    }
    return nullptr;
}

const Assignment* Gradebook::find_assignment(const std::string& name) const {
    for (const auto& a : assignments_) {
        if (a.name() == name) return &a;
    }
    return nullptr;
}

bool Gradebook::enter_grade(const std::string& full_name, const std::string& assignment_name, int points) {
    Student* student = find_student_by_full_name(full_name);
    if (!student) {
        return false;
    }

    const Assignment* assignment = find_assignment(assignment_name);
    if (!assignment) {
        return false;
    }

    if (points < 0 || points > assignment->max_points()) {
        return false;
    }

    grades_[student->id()][assignment_name] = points;
    return true;
}

std::string Gradebook::report() const {
    std::ostringstream out;

    out << "Last_Name,First_Name,Student_Id";
    for (const auto& a : assignments_) {
        std::string col = a.name();
        for (auto& ch : col) {
            if (ch == ' ') ch = '_';
        }
        out << "," << col;
    }
    out << "\n";


    for (const auto& s : students_) {
        out << s.last_name() << "," << s.first_name() << "," << s.id();

        for (const auto& a : assignments_) {
            auto student_it = grades_.find(s.id());
            if (student_it != grades_.end()) {
                auto grade_it = student_it->second.find(a.name());
                if (grade_it != student_it->second.end()) {
                    out << "," << grade_it->second;
                } else {
                    out << ",none";
                }
            } else {
                out << ",none";
            }
        }

        out << "\n";
    }

    return out.str();
}

