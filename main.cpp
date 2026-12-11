#include <iostream>

#include "Enums.h"
#include "OperatingSystem.h"

using namespace std;

// Prints the available MiniOS commands.
void printMenu() {
  cout << "\n=== MiniOS Console Menu===\n"
       << "1. Create a Scheduler\n"
       << "2. Add a Process\n"
       << "3. Select Active Scheduler\n"
       << "4. Run Simulation\n"
       << "5. Reset Simulation\n"
       << "6. View Processes\n"
       << "7. View Ready Queue\n"
       << "8. View Timeline\n"
       << "9. View All Schedulers\n"
       << "10. Compare Two Schedulers\n"
       << "11. Exit\n"
       << "\nEnter choice: ";
}

// Reads a menu choice and rejects values outside the menu range.
bool readChoice(int& choiceValue) {
  if (!(cin >> choiceValue) || choiceValue <= 0 || choiceValue > 11) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "Invalid Option Please Reenter Your Choice" << endl;
    return false;
  }
  cin.ignore(10000, '\n');
  return true;
}

// Runs the menu loop and sends each choice to the operating system.
int main() {
  int choice;
  OperatingSystem operatingSystem;
  while (true) {
    printMenu();
    if (readChoice(choice) == false) {
      continue;
    }

    switch (choice) {
      case 1:
        operatingSystem.createScheduler();
        break;
      case 2:
        operatingSystem.addProcess();
        break;
      case 3:
        operatingSystem.selectScheduler();
        break;
      case 4: {
        int inputTicks = 0;
        cout << "Enter The Number Of Ticks (0 = The Simulation Will Run Until "
                "All Processes Finish): "
             << endl;
        if (!(cin >> inputTicks)) {
          cin.clear();
          cin.ignore(10000, '\n');
          cout << "ERROR: INVALID INPUT" << endl;
          break;
        }
        cin.ignore(10000, '\n');
        operatingSystem.runSimulation(inputTicks);
        break;
      }
      case 5:
        operatingSystem.resetSimulation();
        break;
      case 6:
        operatingSystem.viewProcesses();
        break;
      case 7:
        operatingSystem.viewReadyQueue();
        break;
      case 8:
        operatingSystem.viewTimeLine();
        break;
      case 9:
        operatingSystem.displayAllSchedulers();
        break;
      case 10:
        operatingSystem.compareSchedulers();
        break;
      case 11:
        cout << "Exiting Program and Freeing Memory" << endl;
        return 0;
    }
  }
  return 0;
}