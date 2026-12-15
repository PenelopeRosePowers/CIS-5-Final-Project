// CIS 5 Final Project
// Programming Concepts and Methodology I
// Moreno Valley College, Fall 2026
// Student name:
//
// Write your program in this file. Your program must use variables,
// if/else, a loop, functions, at least one array, a pointer, a
// reference, std::string, a struct, iostream, iomanip (including setw),
// and one additional library from Week 15: fstream, cctype, or rand.
// Classes, the vector container, and images are not allowed.

#include <iostream>
#include <iomanip>
#include <string>
#include <fstream>

struct Student {
  std::string name;
  double score;
};

void inputStudent(Student& s){
  std::cout << "Name: ";
  std::getline(std::cin, s.name);

  std::cout << "Score: ";
  std::cin >> s.score;
  std::cin.ignore(1000, '\n');
}

void applyCurve(double* scorePtr, double bonus){
  if(scorePtr != nullptr){
    *scorePtr += bonus;
    if (*scorePtr >100.0) {
      *scorePtr = 100.0;
    }
  }
}

void printAndSaveReport(const Student roster[], int size){
  std::ofstream outFile("report.txt");

  std::cout << "\n" << std::left << std::setw(12) << "Name"
  << std::right << std::setw(8) << "Score"
  << std::right << std::setw(10) << "Status" << "\n";

  if (outFile.is_open()){
    outFile << std::left << std::setw(12) << "Name"
    << std::right << std::setw(8) << "Score"
    << std::right << std::setw(10) << "Status" << "\n";
  }
  for (int i = 0; i <size; ++i){
    std::string status;
    if (roster[i].score >= 70.0){
      status = "Pass";
    } else {
      status = "Review";
    }
    std::cout << std::left << std::setw(12) << roster[i].name
    << std::right << std::setw(8) << std::fixed << std::setprecision(1) << roster[i].score
    << std::right << std::setw(10) << status << "\n";

    if (outFile.is_open()){
      outFile << std::left << std::setw(12) << roster[i].name
      << std::right << std::setw(8) << std::fixed << std::setprecision(1) << roster[i].score
      << std::right << std::setw(10) << status << "\n";
    }
  }
}

int main() {
  std::cout << "CIS 5 Final Project\n";
  const int NUM_STUDENTS = 3;
  Student roster[NUM_STUDENTS];
  for(int i = 0; i < NUM_STUDENTS; ++i){
    inputStudent(roster[i]);

    if (roster[i].score < 65.0){
      applyCurve(&roster[i].score, 2.0);
    }
  }
  printAndSaveReport(roster, NUM_STUDENTS);
  return 0;
}
