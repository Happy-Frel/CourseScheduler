#include "io.hpp"

#include <algorithm>
#include <fstream>
#include <sstream>

static void readCourses(const std::string& folder, std::vector<Course>& courses) {
    courses.clear();
    std::ifstream file(folder + "/courses.csv");
    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::istringstream row(line);
        Course course;
        std::string course_name;
        std::getline(row, course.course_id, ',');
        std::getline(row, course_name, ',');
        std::getline(row, course.teacher_id, ',');
        row >> course.class_id;
        courses.push_back(course);
    }
}

static void readTeachers(const std::string& folder, std::vector<Teacher>& teachers) {
    teachers.clear();
    std::ifstream file(folder + "/teacher_availability.csv");
    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::istringstream row(line);
        std::string teacher_id;
        std::string slot_id;
        std::getline(row, teacher_id, ',');
        std::getline(row, slot_id);
        if (!slot_id.empty() && slot_id.back() == '\r')
            slot_id.pop_back();

        bool found = false;
        for (Teacher& teacher : teachers) {
            if (teacher.teacher_id == teacher_id) {
                teacher.available_slots.push_back(slot_id);
                found = true;
                break;
            }
        }
        if (!found) {
            teachers.push_back({teacher_id, {slot_id}});
        }
    }
}

static void readClasses(const std::string& folder, std::vector<Class>& classes) {
    classes.clear();
    std::ifstream file(folder + "/classes.csv");
    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::istringstream row(line);
        Class cls;
        std::getline(row, cls.class_id, ',');
        row >> cls.students;
        classes.push_back(cls);
    }
}

static void readRooms(const std::string& folder, std::vector<Room>& rooms) {
    rooms.clear();
    std::ifstream file(folder + "/rooms.csv");
    std::string line;
    std::getline(file, line);

    while (std::getline(file, line)) {
        std::istringstream row(line);
        Room room;
        std::getline(row, room.room_id, ',');
        row >> room.capacity;
        rooms.push_back(room);
    }
}

static bool readSlots(const std::string& folder, std::vector<std::string>& slotIds) {
    slotIds.clear();
    std::ifstream file(folder + "/slots.csv");
    std::string slotId;
    if (!std::getline(file, slotId))
        return false;

    while (std::getline(file, slotId)) {
        if (!slotId.empty() && slotId.back() == '\r')
            slotId.pop_back();
        if (!slotId.empty())
            slotIds.push_back(slotId);
    }
    return !file.bad();
}

bool readInput(const std::string& folder,
               std::vector<Course>& courses,
               std::vector<Teacher>& teachers,
               std::vector<Class>& classes,
               std::vector<Room>& rooms,
               std::vector<std::string>& slotIds) {
    readCourses(folder, courses);
    readTeachers(folder, teachers);
    readClasses(folder, classes);
    readRooms(folder, rooms);
    return readSlots(folder, slotIds);
}

void writeOutput(const std::string& path, std::vector<Schedule> schedules) {
    std::ofstream file(path + "/schedule.csv");
    if (schedules.empty()) {
        file << "NO SOLUTION\n";
        return;
    }

    std::sort(schedules.begin(), schedules.end(), [](const Schedule& a, const Schedule& b) {
        return a.course_id < b.course_id;
    });

    file << "course_id,slot_id,room_id\n";
    for (const Schedule& schedule : schedules) {
        file << schedule.course_id << ',' << schedule.slot_id << ',' << schedule.room_id << '\n';
    }
}
