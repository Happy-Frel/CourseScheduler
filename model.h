#pragma once

#include <string>
#include <vector>

struct Course {
    std::string course_id;
    std::string teacher_id;
    std::string class_id;
};

struct Teacher {
    std::string teacher_id;
    std::vector<std::string> available_slots;  // 同一教师的所有可用时段
};

struct Class {
    std::string class_id;
    int students;
};

struct Room {
    std::string room_id;
    int capacity;
};

struct Schedule {
    std::string course_id;
    std::string slot_id;
    std::string room_id;
};
