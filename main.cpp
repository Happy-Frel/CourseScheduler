#include <iostream>
#include "model.hpp"
#include "io.hpp"
#include "scheduler.hpp"

int main(int argc, char* argv[]) {

    if (argc != 2) {
        std::cerr << "Usage: CourseScheduler <folder>\n";
        return 1;
    }

    std::string folder = argv[1];

    std::vector<Course> courses;
    std::vector<Teacher> teachers;
    std::vector<Class> classes;
    std::vector<Room> rooms;

    readInput(folder, courses, teachers, classes, rooms);

    Scheduler scheduler(courses, teachers, classes, rooms);

    std::vector<Schedule> result = scheduler.buildSchedule();

    writeOutput(folder, result);

    return 0;
}
