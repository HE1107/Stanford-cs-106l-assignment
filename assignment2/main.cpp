/*
 * CS106L Assignment 2: Marriage Pact
 * Created by Haven Whitney with modifications by Fabio Ibanez & Jacob Roberts-Baca.
 *
 * Welcome to Assignment 2 of CS106L! Please complete each STUDENT TODO
 * in this file. You do not need to modify any other files.
 *
 */

#include <fstream>
#include <sstream>
#include <iostream>
#include <queue>
#include <set>
#include <string>
#include <unordered_set>

std::string kYourName = "Jacson He"; // Don't forget to change this!

/**
 * Takes in a file name and returns a set containing all of the applicant names as a set.
 *
 * @param filename  The name of the file to read.
 *                  Each line of the file will be a single applicant's name.
 * @returns         A set of all applicant names read from the file.
 *
 * @remark Feel free to change the return type of this function (and the function
 * below it) to use a `std::unordered_set` instead. If you do so, make sure
 * to also change the corresponding functions in `utils.h`.
 */
std::set<std::string> get_applicants(std::string filename) {
  std::ifstream input_file(filename);
  std::set<std::string> name;

  if(input_file.is_open()){
    std::string s;
    while(getline(input_file,s)){
      name.insert(s);
    }
    input_file.close();
  }
  return name;
  // STUDENT TODO: Implement this function.
}

std::string extract_name(const std::string& fullname){
  std::istringstream iss(fullname);
  std::string first,last;
  iss >> first >> last;
  return std::string(1,first[0]) + std::string(1,last[0]);
}

bool match(std::string name){
  return extract_name(name) == extract_name(kYourName);
}
/**
 * Takes in a set of student names by reference and returns a queue of names
 * that match the given student name.
 *
 * @param name      The returned queue of names should have the same initials as this name.
 * @param students  The set of student names.
 * @return          A queue containing pointers to each matching name.
 */
std::queue<const std::string*> find_matches(std::string name, std::set<std::string>& students) {
  std::queue<const std::string*> same_first_name;

  for(std::set<std::string>::iterator it =students.begin();it!=students.end();++it){
    if(match(*it)){
      same_first_name.push(&*it);
    }
  }
  return same_first_name;
  // STUDENT TODO: Implement this function.
}

/**
 * Takes in a queue of pointers to possible matches and determines the one true match!
 *
 * You can implement this function however you'd like, but try to do something a bit
 * more complicated than a simple `pop()`.
 *
 * @param matches The queue of possible matches.
 * @return        Your magical one true love.
 *                Will return "NO MATCHES FOUND." if `matches` is empty.
 */
std::string get_match(std::queue<const std::string*>& matches) {
  if (matches.empty()) {
        return "NO MATCHES FOUND.";
    }

    std::srand(std::time(nullptr));
    int idx = std::rand() % matches.size();

    for (int i = 0; i < idx; i++) {
        matches.pop();
    }
    return *matches.front();
  // STUDENT TODO: Implement this function.
}

/* #### Please don't remove this line! #### */
#include "autograder/utils.hpp"
