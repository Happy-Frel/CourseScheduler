#pragma once

#include <string>
#include <vector>

struct Course {
    std::string id; // CSV中的原始字符串编号
    int teacher;    // 教师数组的下标
    int group;      // 班级数组的下标
};

struct Teacher {
    std::string id;
    std::vector<bool> available_slots;  
};

struct Group {
    std::string id;
    int students;
    std::vector<bool> available_slots;  //动态可用时段
    std::vector<bool> available_rooms;  //静态教室容量匹配关系
};

struct Room {
    std::string id;
    int capacity;
    std::vector<bool> available_slots;
};

struct Assignment {
    int slot;   // 时段数组的下标
    int room;   // 教室数组的下标
};