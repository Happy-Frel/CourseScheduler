#include "scheduler.hpp"

#include <cmath>
#include <limits>
#include <string>
#include <stdbool.h>

Scheduler::Scheduler(std::vector<Course>& courses,
                     std::vector<Teacher>& teachers,
                     std::vector<Class>& classes,
                     std::vector<Room>& rooms,
                     const std::vector<std::string>& slotIds)
    : courses(courses), teachers(teachers), classes(classes), rooms(rooms) {
    // File order defines adjacency for the consecutive-class penalty.
    for (const std::string& id : slotIds)
        slotIndex.emplace(id, slotIndex.size());

    slots.resize(slotIndex.size());
    for (Slot& slot : slots) {
        slot.classes.resize(classes.size(), false);
        slot.teachers.resize(teachers.size(), false);
        slot.rooms.resize(rooms.size(), false);
    }
}

void Scheduler::findSchedules(std::size_t courseIndex) {
    double penalty = calculatePenalty();

    if (penalty >= lowestPenalty)
        return;

    if (courseIndex == courses.size()) {
        lowestPenalty = penalty;
        bestSchedule = currentSchedule;
        return;
    }
    
    const Course& currentCourse = courses[courseIndex];
    int teacherIndex = std::stoi(currentCourse.teacher_id.substr(1)) - 1;
    int classIndex = std::stoi(currentCourse.class_id.substr(1)) - 1;

    for (const std::string& slotID : teachers[teacherIndex].available_slots){
        const auto it = slotIndex.find(slotID);
        if (it == slotIndex.end())
            continue;
        const std::size_t t = it->second;

        if (slots[t].teachers[teacherIndex] || 
            slots[t].classes[classIndex])
            continue;

        for (std::size_t r = 0; r < rooms.size(); r++){
            if (rooms[r].capacity < classes[classIndex].students || 
                slots[t].rooms[r])
                continue;
            
            slots[t].classes[classIndex] 
            = slots[t].rooms[r] 
            = slots[t].teachers[teacherIndex] 
            = true;

            currentSchedule.push_back({
                currentCourse.course_id,
                slotID,
                rooms[r].room_id
            });

            findSchedules(courseIndex + 1);

            slots[t].classes[classIndex] 
            = slots[t].rooms[r] 
            = slots[t].teachers[teacherIndex] 
            = false;

            currentSchedule.pop_back();
        }
    }
}

std::vector<Schedule> Scheduler::buildSchedule() {
    findSchedules(0);
    return bestSchedule;
}

double Scheduler::calculatePenalty() const {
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

    return totalPenalty;
}
