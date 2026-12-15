#pragma once

#include <vector>
#include "model.hpp"

class Scheduler {
private:
    struct Slot {
        std::vector<bool> classes;
        std::vector<bool> teachers;
    };

    std::vector<Course>& courses;
    std::vector<Teacher>& teachers;
    std::vector<Class>& classes;
    std::vector<Slot> slots;
    const int classFactor = 1;
    const int teacherFactor = 1;

public:
    Scheduler(std::vector<Course>& courses,
              std::vector<Teacher>& teachers,
              std::vector<Class>& classes);

    std::vector<Schedule> selectBestSchedule(
        const std::vector<std::vector<Schedule>>& candidates);
};
