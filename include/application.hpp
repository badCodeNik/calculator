#pragma once

#include "task.hpp"

int applicationRun(int argc, char* argv[]);

ParseStatus makeTask(int argc, char* argv[], Task& task);

void makeCalculate(Task& task);

void printResult(const Task& task);

void printHelp();
