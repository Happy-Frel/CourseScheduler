#include "scheduler.hpp"

#include <cmath>
#include <limits>
#include <string>

Scheduler::Scheduler(std::vector<Course>& courses,
                     std::vector<Teacher>& teachers,
                     std::vector<Class>& classes,
                     std::vector<Room>& rooms)
    : courses(courses), teachers(teachers), classes(classes), rooms(rooms){
    int maxSlot = 0;
    for (const Teacher& teacher : teachers) {
        for (const std::string& slotId : teacher.available_slots) {
            int slotNumber = std::stoi(slotId.substr(1));
            if (slotNumber > maxSlot) {
                maxSlot = slotNumber;
            }
        }
    }

    slots.resize(maxSlot);
    for (Slot& slot : slots) {
        slot.classes.resize(classes.size(), false);
        slot.teachers.resize(teachers.size(), false);
        slot.rooms.resize(rooms.size(), false);
    }
}

bool Scheduler::findSchedules(std::size_t courseIndex) {

}

std::vector<Schedule> Scheduler::buildSchedule() {

}

std::vector<Schedule> Scheduler::selectBestSchedule(
    const std::vector<std::vector<Schedule>>& candidates) {
    if (candidates.empty()) {
        return {};
    }

    if (candidates.size() == 1) {
        return candidates[0];
    }

    double lowestPenalty = std::numeric_limits<double>::infinity();
    std::vector<Schedule> bestSchedule;

    for (const std::vector<Schedule>& candidate : candidates) {
        for (Slot& slot : slots) {
            slot.classes.assign(classes.size(), false);
            slot.teachers.assign(teachers.size(), false);
        }

        for (const Schedule& entry : candidate) {
            int slotIndex = std::stoi(entry.slot_id.substr(1)) - 1;
            for (const Course& course : courses) {
                if (course.course_id == entry.course_id) {
                    int classIndex = std::stoi(course.class_id.substr(1)) - 1;
                    int teacherIndex = std::stoi(course.teacher_id.substr(1)) - 1;

                    slots[slotIndex].classes[classIndex] = true;
                    slots[slotIndex].teachers[teacherIndex] = true;
                    break;
                }
            }
        }

        std::vector<int> classStreaks(classes.size(), 0);
        std::vector<int> teacherStreaks(teachers.size(), 0);
        double totalPenalty = 0.0;

        for (std::size_t i = 1; i < slots.size(); ++i) {
            double classPenalty = 0.0;
            for (std::size_t j = 0; j < classes.size(); ++j) {
                if (slots[i].classes[j] && slots[i - 1].classes[j]) {
                    ++classStreaks[j];
                } else {
                    classStreaks[j] = 0;
                }
                classPenalty += std::exp(classStreaks[j]) - 1.0;
            }

            double teacherPenalty = 0.0;
            for (std::size_t j = 0; j < teachers.size(); ++j) {
                if (slots[i].teachers[j] && slots[i - 1].teachers[j]) {
                    ++teacherStreaks[j];
                } else {
                    teacherStreaks[j] = 0;
                }
                teacherPenalty += std::exp(teacherStreaks[j]) - 1.0;
            }

            totalPenalty += classPenalty * classFactor + teacherPenalty * teacherFactor;
        }

        if (totalPenalty < lowestPenalty) {
            lowestPenalty = totalPenalty;
            bestSchedule = candidate;
        }
    }

    return bestSchedule;
}
