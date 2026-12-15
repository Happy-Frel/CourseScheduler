#pragma once

#include <vector>
#include "model.hpp"

class Scheduler {
private:
    std::vector<Course>& courses;
    std::vector<Teacher>& teachers;
    std::vector<Class>& classes;

public:
    Scheduler(std::vector<Course>& courses,
              std::vector<Teacher>& teachers,
              std::vector<Class>& classes);

    std::vector<Schedule> buildSchedule(
        const std::vector<std::vector<Schedule>>& groups);
};
