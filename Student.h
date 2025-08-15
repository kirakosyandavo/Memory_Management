#ifndef STUDENT_H
#define STUDENT_H
#include<iostream>
class Student {
public:
    Student(const std::string& anun, int ages, double grade)
        : name(anun), age(ages), average_grade(grade) {}

    std::string show_name() const { return name; }
    int show_age() const { return age; }

private:
    std::string name;
    int age;
    double average_grade; 
};
#endif