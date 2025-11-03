#pragma once
#include <string>

class Student {
private:
    std::string first_name_;
    std::string last_name_;
    std::string id_;

public:
    Student(const std::string& first, const std::string& last, const std::string& id) : first_name_(first), last_name_(last), id_(id) {
    }

    const std::string& first_name() const {
        return first_name_;
    }
    const std::string& last_name() const {
        return last_name_;
    }
    const std::string& id() const {
        return id_;
    }
};


