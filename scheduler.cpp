#include "scheduler.hpp"

Scheduler::Scheduler(std::vector<Course>& courses,
                     std::vector<Teacher>& teachers,
                     std::vector<Class>& classes)
    : courses(courses), teachers(teachers), classes(classes) {}

std::vector<Schedule> Scheduler::buildSchedule(
    const std::vector<std::vector<Schedule>>& groups) {
    if (groups.empty()) {
        return {};
    }

    if (groups.size() == 1) {
        return groups[0];
    }
}
