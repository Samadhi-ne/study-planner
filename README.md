# Study Planner

A C++ console program that helps students plan for exams. It tracks exam dates, topic progress, and suggests how many hours to study each day.

## Features
- Add subjects with exam dates and number of topics
- Subjects sorted automatically by closest exam
- Track progress as topics are completed (with percentage)
- Daily study-hour suggestions based on days left and topics remaining
- Data saved to a file, so nothing is lost when you close the program
- Input checks so wrong entries don't crash the program
- Delete subjects you no longer need<img width="383" height="45" alt="screenshot" src="https://github.com/user-attachments/assets/5fdc4a0b-b389-4b38-be8a-535b45dcf5df" />


## What I learned
- Structs and vectors to store and organise data
- Sorting with a custom comparison function
- Working with dates and time in C++
- Reading and writing files
- Validating user input
- Using Git and GitHub

## How to run
g++ -std=c++14 studypl.cpp -o planner
./planner
