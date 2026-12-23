#pragma once

#include <vector>
#include <unordered_map>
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
    std::unordered_map<std::string, std::size_t> slotIndex;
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
              std::vector<Room>& rooms,
              const std::vector<std::string>& slotIds);

    std::vector<Schedule> buildSchedule();
};
