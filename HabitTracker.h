#ifndef HABITTRACKER_H
#define HABITTRACKER_H

#include <vector>
#include <iostream>
#include <fstream>
#include <string>

using namespace std;

class Habit {
private:
  string name;
  string frequency;
  string timeOfDay;
  int completedToday;
  int totalCompleted;

  friend class User;

public:
  Habit(string n, string f, string t);

  string getName();
  void display();
  Habit& operator++();
  void save(ofstream &habitFile);
};

class User{
private:
  string firstName;
  string lastName;
  vector<Habit> habitsTracked;

public:
  User(string f = "", string l = "");

  string getFullName();
  vector<Habit>& getHabits();

  void addHabit(Habit h);
  void displayHabits();
  void markHabitCompleted();
  void deleteHabit();
};

vector<User*> userList; 

void showMenu();
void addHabitToFile(Habit &h);
void addCustomHabit();
void chooseHabit(User &user);
void displayHabitChosen(User* user);
User* createUser();
void searchUser();

#endif 