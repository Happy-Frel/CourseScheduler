#pragma once

#include <string>
#include <vector>
#include "model.hpp"

void readInput(const std::string& folder,
               std::vector<Course>& courses,
               std::vector<Teacher>& teachers,
               std::vector<Class>& classes,
               std::vector<Room>& rooms);

void writeOutput(const std::string& path, std::vector<Schedule> schedules);
