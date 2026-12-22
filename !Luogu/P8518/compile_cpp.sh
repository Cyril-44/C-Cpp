#!/bin/bash

problem=candies
grader_name=grader

g++ -std=gnu++17 -g3 -D_GLIBCXX_DEBUG -Wall -pipe -o "${problem}" "${grader_name}.cpp" "${problem}.cpp"
