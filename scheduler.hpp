#pragma once

#include <vector>
#include <limits>
#include "model.hpp"

class Scheduler {
private:
    struct Slot {
        std::vector<bool> classes;
        std::vector<bool> teachers;
        std::vector<bool> rooms;
    };

    std::vector<Course>& courses;
    std::vector<Teacher>& teachers;
    std::vector<Class>& classes;
    std::vector<Room>& rooms;

    std::vector<Slot> slots;
    std::vector<Schedule> currentSchedule;

    double lowestPenalty = std::numeric_limits<double>::infinity();
    std::vector<Schedule> bestSchedule;

    void findSchedules(std::size_t courseIndex);
    double calculatePenalty() const;

    const int classFactor = 1;
    const int teacherFactor = 1;

public:
    Scheduler(std::vector<Course>& courses,
              std::vector<Teacher>& teachers,
              std::vector<Class>& classes,
              std::vector<Room>& rooms);

    std::vector<Schedule> buildSchedule();

    std::vector<Schedule> selectBestSchedule(
        const std::vector<std::vector<Schedule>>& candidates);
};
