#include <iostream>
#include<fstream>
#include <vector>
#include <string>
using namespace std;

class Habit { // introduced class
private:
  string name;
  string frequency;
  string timeOfDay;
  int completedToday;
  int totalCompleted;

  friend class User;  // friend


public:
  Habit(string n, string f, string t) {
    name = n;
    frequency = f;
    timeOfDay = t;
    completedToday = 1;
    totalCompleted = 0;
  }

  string getName() {
    return name;
  }  

  void display() {
    cout << "Habit: " << name << "\n"
      << "Frequency: " << frequency << "\n"
      << "Time of Day: " << timeOfDay << "\n"
      << "Completed Today: " << completedToday << "\n"
      << "Total Days Completed: " << totalCompleted << endl;
  }

   Habit& operator++() { //Operator overload
    completedToday++;
    totalCompleted++;
    return *this;
   }

  void save(ofstream &habitFile){ //ofstream
    habitFile << name <<"\n";
    habitFile << frequency << "\n";
    habitFile << timeOfDay << "\n";
    habitFile << completedToday << "\n";
    habitFile << totalCompleted << "\n";
  }

};

class User {
private:
  string firstName;
  string lastName;
  vector<Habit> habitsTracked;

public:
  User(string f = "", string l = "") {
    firstName = f;
    lastName = l;
  }

  string getFullName() {
    return firstName + " " + lastName;
  }

  vector<Habit>& getHabits() {
    return habitsTracked;
  }

  void addHabit(Habit h) {
    habitsTracked.push_back(h);
  }

  void displayHabits() {
    if (habitsTracked.empty()) {
        cout << "No habits tracked yet!\n";
        return;
    }
    cout << "\n===== TRACKED HABITS =====\n";
    for (int i = 0; i < habitsTracked.size(); i++) {
        habitsTracked[i].display();
    }
  }

  void markHabitCompleted() {
    if (habitsTracked.empty()) {
        cout << "No habits to complete.\n";
        return;
    }
    cout << "\nWhich habit did you complete?\n";
    for (int i = 0; i < habitsTracked.size(); i++) {
        cout << i+1 << ". " << habitsTracked[i].name << endl;
    }
    int choice;
    cin >> choice;
    if (choice < 1 || choice > habitsTracked.size()) {
        cout << "Invalid choice.\n";
        return;
    }
    ++habitsTracked[choice - 1];
    cout << "Habit marked as completed!\n";
  }

  void deleteHabit() {
    if (habitsTracked.empty()) {
        cout << "No habits to delete.\n";
        return;
    }

    cout << "\nWhich habit do you want to delete?\n";
    for (int i = 0; i < habitsTracked.size(); i++)
      cout << i + 1 << ". " << habitsTracked[i].name << endl;

    int choice;
    cin >> choice;

    if (choice < 1 || choice > habitsTracked.size()) {
      cout << "Invalid choice.\n";
      return;
    }

    ifstream inFile("habits.txt"); // file stream
    ofstream outFile("temp.txt");

    if (!inFile || !outFile) {
      cout << "Error opening file.\n";
      return;
    }

    string line;
    string target = habitsTracked[choice - 1].name;
    bool skip = false;

    while (getline(inFile, line)) {
      if (line == target) {
          skip = true;
          continue;
      }
      if (skip) {
          for (int i = 0; i < 4; i++)
              getline(inFile, line);
          skip = false;
          continue;
      }
      outFile << line << "\n";
    }

    inFile.close();
    outFile.close();

    remove("habits.txt");
    rename("temp.txt", "habits.txt");

    habitsTracked.erase(habitsTracked.begin() + choice - 1);

    cout << "Habit deleted successfully.\n";
  }
};

vector<User*> userList; //using vector because we need flexibility

vector<string> habitNames = {
  "Exercise",
  "Eating Healthy",
  "Walking/Running",
  "Gratitude",
  "Sleep 8hrs",
  "Meditate",
  "Drink more water",
  "Mindfulness",
  "Journaling",
  "Take Medication/Supplements",
  "Reading"
};

string timeFrames[] = {
"daily",
"every other day",
"weekly",
"monthly"
};

string dayTimes[] = {
"morning",
"afternoon",
"evening"
};

void showMenu() {
  cout << "\n========== MENU ==========\n";
  for (int i = 0; i < habitNames.size(); i++)
      cout << (i+1) << ". " << habitNames[i] << endl;
  cout << habitNames.size()+1 << ". Add Custom Habit\n";
  cout << habitNames.size()+2 << ". View Tracked Habits\n";
  cout << habitNames.size() + 3 << ". Delete a Habit\n";
  cout << "0. Exit\n";
}

void addHabitToFile(Habit &h){
  try { // introduced exceptions
      ofstream oFile("habits.txt", ios::app);
      if (!oFile) throw runtime_error("Could not open habits.txt!");
      h.save(oFile);
      oFile.close();
      cout << "\nHabit saved to habits file. Press Enter to continue.";
  } catch (const exception &e) {
      cout << "Error: " << e.what() << endl;
  }
  cin.ignore();
  cin.get();
}

void addCustomHabit() {
  cin.ignore();
  string newHabit;
  cout << "Enter custom habit name: ";
  getline(cin,newHabit);
  habitNames.push_back(newHabit);
  cout << "Custom habit added!\n";
}

void chooseHabit(User &user) {
  while(true) {
    showMenu();

    int habitChoice;
    cout << "\n\nChoose Habit Number: ";
    cin >> habitChoice;

    if(habitChoice == 0) break;

    if(habitChoice == habitNames.size() + 1) {
      addCustomHabit();
      continue; 
    }
    else if(habitChoice == habitNames.size() + 2) {
      user.displayHabits();
      continue; 
    }
    else if (habitChoice == habitNames.size() + 3) {
      user.deleteHabit();
      continue; 
    }
    else if(habitChoice < 1 && habitChoice > habitNames.size()) {
      cout << "Invalid Choice.";
      continue;
    }
      string name = habitNames[habitChoice - 1];

      cout << "\n\nChoose frequency:\n";
      for(int i = 0; i < 4; i++) 
        cout << (i+1) << ". " << timeFrames[i] << endl;
      
      int f;
      cout << "\n\nEntered choice: ";
      cin >> f;
      if(f < 1 || f > 4) f = 1;
      string freq = timeFrames[f-1];

      cout << "\n\nChoose time of day:\n";
      for(int i = 0; i < 3; i++) 
        cout << (i+1) << ". " << dayTimes[i] << endl;
      int t;
      cout << "Entered choice: ";
      cin >> t;
      if(t < 1 || t > 3) t = 1;
      string time = dayTimes[t-1];

      Habit newHabit(name,freq,time);
      user.addHabit(newHabit);
      addHabitToFile(newHabit);

      cout << "Habit added successfully!\n";
      char another;
      cout << "Add another habit? (y/n): ";
      cin >> another;
      if(another != 'y' && another != 'Y') break;
  }
}

// Pointer
void displayHabitChosen(User* user){
  user->displayHabits();
}

// Pointer 
User* createUser() {
  string f;
  string l;
  cout << "Enter first name: ";
  cin >> f;
  cout << "Enter last name: ";
  cin >> l;
  return new User(f,l); // dynamic memory allocation
}

void searchUser() {
  string name;
  cout << "If searching, enter full name: ";
  cin.ignore();
  getline(cin, name);

  bool found = false;
  for (int i = 0; i < userList.size(); i++) {
    if (userList[i]->getFullName() == name) {
      cout << "User found: " << userList[i]->getFullName() << endl;
      cout << "===== USER'S HABITS TRACKING =====\n";
      userList[i]->displayHabits();

           // Ask the user if they want to mark a habit completed after search
      char choice;
      cout << "\nDo you want to mark a habit as completed? (y/n): ";
      cin >> choice;
      if (choice == 'y' || choice == 'Y') {
          userList[i]->markHabitCompleted(); // calls the member function
      }

      found = true;
      break;
    }
   }
   if (!found) {
    cout << "User not found!\n";
   }
}
