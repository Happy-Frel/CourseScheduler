#pragma once

#include <string>
#include <vector>
#include "model.h"

void readInput(const std::string& folder,
               std::vector<Course>* courses,
               std::vector<Teacher>* teachers,
               std::vector<Class>* classes,
               std::vector<Room>* rooms);
