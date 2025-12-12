#include <iostream>
#include "HabitTracker.h"

using namespace std;

int main() {
  cout << "Welcome to Habit Tracker!\n";

  User* user = createUser();
  userList.push_back(user);
  chooseHabit(*user);
  displayHabitChosen(user);
  searchUser();
  
  cout << "Exit\n";
  return 0;
}