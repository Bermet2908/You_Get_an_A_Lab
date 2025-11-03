#pragma once
#include <string>

class Assignment {
private:
    std::string name_;
    int max_points_;

public:
    Assignment(const std::string& name, int max_points) : name_(name), max_points_(max_points) {
    }

    const std::string& name() const {
        return name_;
    }
    int max_points() const {
        return max_points_;
    }
};


