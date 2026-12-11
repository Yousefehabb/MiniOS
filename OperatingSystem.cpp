#include "OperatingSystem.h"

#include <iomanip>
#include <iostream>
#include <string>

#include "AgingPriorityScheduler.h"
#include "Enums.h"
#include "GanttEntry.h"
#include "PriorityScheduler.h"
#include "Process.h"
#include "ReadyQueue.h"
#include "Scheduler.h"

using namespace std;

// Allocates the main arrays and creates the two default schedulers.
OperatingSystem::OperatingSystem()
    : schedulers(new Scheduler*[10]),
      processes(new Process*[100]),
      timeline(new GanttEntry*[1000]),
      readyQueue("ReadyQueue"),
      activeScheduler(nullptr),
      currentTick(0),
      totalMemoryKB(1024),
      schedulerCount(0),
      processCount(0),
      timelineCount(0),
      nextSchedulerId(1),
      nextProcessId(1),
      nextEntryId(1) {
  for (int i = 0; i < 10; i++) {
    schedulers[i] = nullptr;
  }
  for (int j = 0; j < 100; j++) {
    processes[j] = nullptr;
  }
  for (int k = 0; k < 1000; k++) {
    timeline[k] = nullptr;
  }

  schedulers[schedulerCount] = new PriorityScheduler(
      nextSchedulerId++, "Priority", "Priority Scheduler", false);
  schedulerCount++;
  schedulers[schedulerCount] =
      new AgingPriorityScheduler(nextSchedulerId++, "Aging Priority",
                                 "Aging Priority Scheduler", false, 5, 1);
  schedulerCount++;

  activeScheduler = schedulers[0];
}

// Deletes all objects owned by the operating system and their arrays.
OperatingSystem::~OperatingSystem() {
  for (int i = 0; i < schedulerCount; i++) {
    delete schedulers[i];
  }
  delete[] schedulers;
  for (int j = 0; j < processCount; j++) {
    delete processes[j];
  }
  delete[] processes;
  for (int k = 0; k < timelineCount; k++) {
    delete timeline[k];
  }
  delete[] timeline;
  activeScheduler = nullptr;
}

// Finds a scheduler by ID and returns null if it is not stored.
Scheduler* OperatingSystem::findScheduler(int id) const {
  for (int i = 0; i < schedulerCount; i++) {
    if (schedulers[i] != nullptr && schedulers[i]->getSchedulerId() == id) {
      return schedulers[i];
    }
  }
  return nullptr;
}

// Finds a process by ID and returns null if it is not stored.
Process* OperatingSystem::findProcess(int id) const {
  for (int i = 0; i < processCount; i++) {
    if (processes[i] != nullptr && processes[i]->getProcessId() == id) {
      return processes[i];
    }
  }
  return nullptr;
}

// Adds the memory of every process that has not terminated.
int OperatingSystem::getUsedMemory() const {
  int usedMemory = 0;
  for (int i = 0; i < processCount; i++) {
    if (processes[i] != nullptr &&
        processes[i]->getState() != ProcessState::TERMINATED) {
      usedMemory += processes[i]->getMemoryKB();
    }
  }
  return usedMemory;
}

// Reads scheduler settings and creates the selected scheduler type.
void OperatingSystem::createScheduler() {
  if (schedulerCount >= 10) {
    cout << "\nERROR: MAXIMUM SCHEDULERS COUNT REACHED" << endl;
    return;
  }
  int type = 0;
  string name;
  cout << "Select Scheduler Type (Priority = 1, AgingPriority = 2): " << endl;
  if (!(cin >> type) || type < 1 || type > 2) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  cin.ignore(10000, '\n');
  cout << "Enter Scheduler Name: " << endl;
  getline(cin, name);

  if (type == 1) {
    int preemptiveChoice = 0;
    cout << "Preemptive? (Yes = 1, No = 0)" << endl;
    if (!(cin >> preemptiveChoice) || preemptiveChoice < 0 ||
        preemptiveChoice > 1) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "\nERROR: INVALID INPUT" << endl;
      return;
    }
    schedulers[schedulerCount++] = new PriorityScheduler(
        nextSchedulerId++, name, "Priority Scheduler", preemptiveChoice != 0);
    cout << endl;
    cout << "Priority Scheduler Created With Name: " << name
         << " And ID: " << schedulers[schedulerCount - 1]->getSchedulerId()
         << endl;
  }

  else if (type == 2) {
    int preemptiveChoice = 0;
    int interval = 0;
    int step = 0;
    cout << "Preemptive? (Yes = 1, No = 0)" << endl;
    if (!(cin >> preemptiveChoice) || preemptiveChoice < 0 ||
        preemptiveChoice > 1) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "\nERROR: INVALID INPUT" << endl;
      return;
    }
    cout << "Enter Aging Interval (Ticks): " << endl;
    if (!(cin >> interval) || interval <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "\nERROR: INVALID INPUT" << endl;
      return;
    }
    cout << "Enter Aging Step: " << endl;
    if (!(cin >> step) || step <= 0) {
      cin.clear();
      cin.ignore(10000, '\n');
      cout << "\nERROR: INVALID INPUT" << endl;
      return;
    }
    schedulers[schedulerCount++] = new AgingPriorityScheduler(
        nextSchedulerId++, name, "Aging Priority Scheduler",
        preemptiveChoice != 0, interval, step);
    cout << endl;
    cout << "Aging Priority Scheduler Created With Name: " << name
         << " And ID: " << schedulers[schedulerCount - 1]->getSchedulerId()
         << endl;
  } else {
    cout << "\nERROR: INVALID SCHEDULER TYPE" << endl;
  }
}

// Validates process details and adds a process if memory is available.
void OperatingSystem::addProcess() {
  if (processCount >= 100) {
    cout << "\nERROR: MAXIMUM PROCESS COUNT REACHED" << endl;
    return;
  }

  string name;
  int arrival = 0, burst = 0, priority = 0, memory = 0, classChoice = 0;
  cout << "Enter Process Name: " << endl;
  getline(cin, name);
  cout << "Enter Process Arrival Time (>=0): " << endl;
  if (!(cin >> arrival)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  cout << "Enter Process Burst Time (1 - 50): " << endl;
  if (!(cin >> burst)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  cout << "Enter The Process Priority (1 - 10): " << endl;
  if (!(cin >> priority)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  cout << "Enter Process Memory in KiloBytes (16 - 512 KB): " << endl;
  if (!(cin >> memory)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  cout << "Enter Process Class (INTERACTIVE = 1, BATCH = 2, SYSTEM = 3)"
       << endl;
  if (!(cin >> classChoice)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }
  if (arrival < 0 || burst < 1 || burst > 50 || priority < 1 || priority > 10 ||
      memory < 16 || memory > 512) {
    cout << "\nERROR: ONE OR MORE PROCESS PARAMETER IS OUT OF RANGE" << endl;
    return;
  }
  if (getUsedMemory() + memory > totalMemoryKB) {
    cout << "\nERROR: NOT ENOUGH SPACE TO ADD IN MEMORY" << endl;
    cout << "Remaining Memory: " << totalMemoryKB - getUsedMemory() << endl;
    cout << "Memory of The Current Process: " << memory << endl;
    return;
  }
  ProcessClass processClass = ProcessClass::INTERACTIVE;
  if (classChoice == 2) {
    processClass = ProcessClass::BATCH;
  } else if (classChoice == 3) {
    processClass = ProcessClass::SYSTEM;
  } else if (classChoice != 1) {
    cout << "\nERROR: INVALID PROCESS CLASS" << endl;
    return;
  }

  processes[processCount++] = new Process(nextProcessId++, name, arrival, burst,
                                          priority, memory, processClass);
  cout << endl;
  cout << "Process: " << name << " Created Successfully With ID: "
       << processes[processCount - 1]->getProcessId() << endl;
}

// Makes the scheduler with the entered ID active.
void OperatingSystem::selectScheduler() {
  int id = 0;
  cout << "Enter The ID of The Scheduler You Want to Select: " << endl;
  if (!(cin >> id)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "\nERROR: INVALID INPUT" << endl;
    return;
  }

  Scheduler* selectedScheduler = findScheduler(id);
  if (selectedScheduler == nullptr) {
    cout << "No Scheduler Found With ID: " << id << endl;
    return;
  }

  activeScheduler = selectedScheduler;

  cout << "\nScheduler Found, Active Scheduler Now Is: "
       << activeScheduler->getSchedulerName() << endl;
}

// Clears the timeline and queue, then restores every process.
void OperatingSystem::resetSimulation() {
  currentTick = 0;
  nextEntryId = 1;

  readyQueue.clearQueue();

  for (int i = 0; i < timelineCount; i++) {
    delete timeline[i];
    timeline[i] = nullptr;
  }
  timelineCount = 0;

  for (int j = 0; j < processCount; j++) {
    if (processes[j] != nullptr) {
      processes[j]->reset();
    }
  }
  cout << "\nSimulation Reset" << endl;
}

// Prints the details of all stored processes.
void OperatingSystem::viewProcesses() const {
  if (processCount == 0) {
    cout << "\nNo Processes Found (None Added)" << endl;
  }
  for (int i = 0; i < processCount; i++) {
    if (processes[i] != nullptr) {
      processes[i]->displayProcess();
    }
  }
}

// Prints the ready queue or a message when it is empty.
void OperatingSystem::viewReadyQueue() const {
  if (readyQueue.isEmpty()) {
    cout << "\nThe Queue is Empty (No Processes are Ready yet)" << endl;
  } else {
    cout << readyQueue << endl;
  }
}

// Prints each entry currently stored in the timeline.
void OperatingSystem::viewTimeLine() const {
  if (timelineCount == 0) {
    cout << "\nNo Process TimeLine Found (Processes Not Yet Created)" << endl;
    return;
  }
  for (int i = 0; i < timelineCount; i++) {
    if (timeline[i] != nullptr) {
      cout << *timeline[i] << endl;
    }
  }
}

// Uses the scheduler's overridden display function when it exists.
void printSchedulerInfo(const Scheduler* schedulerToPrint) {
  if (schedulerToPrint != nullptr) {
    schedulerToPrint->displayInfo();
  }
}

// Displays every scheduler through its base-class pointer.
void OperatingSystem::displayAllSchedulers() const {
  for (int i = 0; i < schedulerCount; i++) {
    if (schedulers[i] != nullptr) {
      printSchedulerInfo(schedulers[i]);
    }
  }
}

// Runs the simulation for the requested number of ticks.
void OperatingSystem::runSimulation(int ticks) {
  if (activeScheduler == nullptr) {
    cout << "\nERROR: Cannot Run Simulation (No Active Scheduler)" << endl;
    return;
  }

  if (ticks < 0) {
    cout << "\nERROR: Ticks Cannot Be a Negative Number" << endl;
  }

  int steps = 0;

  while (true) {
    if (steps >= ticks) {
      break;
    }

    if (processCount == 0) {
      cout << "\nERROR: No Processes Found" << endl;
      return;
    }

    if (ticks == 0 && processCount > 0) {
      bool checkState = true;
      for (int i = 0; i < processCount; i++) {
        if (processes[i] != nullptr &&
            processes[i]->getState() != ProcessState::TERMINATED) {
          checkState = false;
          break;
        }
      }
      if (checkState == true) {
        break;
      }
    }

    // Move processes that have arrived from NEW into the ready queue.
    int t = currentTick;

    for (int i = 0; i < processCount; i++) {
      if (processes[i] != nullptr && processes[i]->getArrivalTime() <= t &&
          processes[i]->getState() == ProcessState::NEW) {
        processes[i]->setState(ProcessState::READY);
        readyQueue += processes[i];
      }
    }

    Process* runningProcess = nullptr;
    for (int i = 0; i < processCount; i++) {
      if (processes[i] != nullptr &&
          processes[i]->getState() == ProcessState::RUNNING) {
        runningProcess = processes[i];
        break;
      }
    }

    // Choose a process when the CPU is free or preemption is enabled.
    if (runningProcess == nullptr || activeScheduler->isPreemptive()) {
      Process* previousRunningProcess = runningProcess;

      if (runningProcess != nullptr) {
        runningProcess->setState(ProcessState::READY);
        readyQueue += runningProcess;
        runningProcess = nullptr;
      }

      Process* nextProcess = activeScheduler->selectNext(readyQueue, t);

      if (nextProcess != nullptr) {
        readyQueue -= nextProcess;
        nextProcess->setState(ProcessState::RUNNING);
        runningProcess = nextProcess;

        if (previousRunningProcess != nullptr &&
            previousRunningProcess != runningProcess &&
            previousRunningProcess->getRemainingTime() > 0) {
          for (int i = (timelineCount - 1); i >= 0; i--) {
            if (timeline[i] != nullptr &&
                timeline[i]->getProcess() == previousRunningProcess) {
              timeline[i]->markPreempted();
              break;
            }
          }
        }
      }
    }

    // Run one tick and extend the last timeline entry when possible.
    if (runningProcess != nullptr) {
      runningProcess->runOneTick();

      GanttEntry* lastEntry = nullptr;

      if (timelineCount > 0) {
        lastEntry = timeline[timelineCount - 1];
      }

      if (lastEntry != nullptr && lastEntry->getProcess() == runningProcess &&
          lastEntry->getSlice().getEndTick() == t) {
        lastEntry->extendTo(t + 1);
      } else if (timelineCount < 1000) {
        timeline[timelineCount++] =
            new GanttEntry(nextEntryId++, runningProcess, activeScheduler,
                           TimeSlice(t, t + 1), EntryStatus::RUNNING);
      }

      // Mark a process and its latest timeline entry when it finishes.
      if (runningProcess->getRemainingTime() == 0) {
        runningProcess->setState(ProcessState::TERMINATED);
        runningProcess->setFinishTime(t + 1);
        for (int i = (timelineCount - 1); i >= 0; i--) {
          if (timeline[i] != nullptr &&
              timeline[i]->getProcess() == runningProcess) {
            timeline[i]->markFinished();
            break;
          }
        }
      }
    }

    currentTick++;
    steps++;
  }

  cout << "\nSimulation Ran: " << currentTick << " Tick(s)" << endl;
  cout << "Current Tick Is: " << currentTick << endl;
}

// Runs the same process set with two schedulers and prints their results.
void OperatingSystem::compareSchedulers() {
  Scheduler* currentScheduler = activeScheduler;
  int schedulerId1 = 0, schedulerId2 = 0;

  cout << "Enter The ID of the First Scheduler: " << endl;
  if (!(cin >> schedulerId1)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "INVALID INPUT" << endl;
    return;
  }

  cout << "Enter The ID of the Second Scheduler: " << endl;
  if (!(cin >> schedulerId2)) {
    cin.clear();
    cin.ignore(10000, '\n');
    cout << "INVALID INPUT" << endl;
    return;
  }

  Scheduler* scheduler1 = findScheduler(schedulerId1);
  Scheduler* scheduler2 = findScheduler(schedulerId2);

  if (scheduler1 == nullptr || scheduler2 == nullptr) {
    cout << "\nERROR: Scheduler Not Found" << endl;
    return;
  }

  if (scheduler1->getSchedulerId() == scheduler2->getSchedulerId()) {
    cout << "\nERROR: Please Enter The IDs Of Two Different Schedulers" << endl;
    return;
  }

  if (processCount == 0) {
    cout << "\nERROR: No Processes Added Yet (Add Some Processes First)"
         << endl;
    return;
  }

  Scheduler* comparedScheduler[2] = {scheduler1, scheduler2};
  double avgWaitingTime[2] = {0.0, 0.0};
  double avgTurnAroundTime[2] = {0.0, 0.0};
  double cpuUtilisation[2] = {0.0, 0.0};
  int preemptionCheck[2] = {0, 0};

  for (int c = 0; c < 2; c++) {
    resetSimulation();
    activeScheduler = comparedScheduler[c];
    runSimulation(0);

    int terminatedProcessesCount = 0;
    int sumWaitingTime = 0;
    int sumTurnAroundTime = 0;

    for (int i = 0; i < processCount; i++) {
      if (processes[i] != nullptr &&
          processes[i]->getState() == ProcessState::TERMINATED) {
        terminatedProcessesCount++;
        int waitingTime = processes[i]->calculateWaiting();
        int turnAroundTime = processes[i]->calculateTurnaround();
        sumWaitingTime = sumWaitingTime + waitingTime;
        sumTurnAroundTime = sumTurnAroundTime + turnAroundTime;
      }
    }

    int busyTicks = 0;
    int preemptedEnteriesCount = 0;
    for (int j = 0; j < timelineCount; j++) {
      if (timeline[j] != nullptr) {
        busyTicks = busyTicks + timeline[j]->calculateDuration();
        if (timeline[j]->getStatus() == EntryStatus::PREEMPTED) {
          preemptedEnteriesCount++;
        }
      }
    }

    if (terminatedProcessesCount > 0) {
      avgTurnAroundTime[c] =
          static_cast<double>(sumTurnAroundTime) / terminatedProcessesCount;
      avgWaitingTime[c] =
          static_cast<double>(sumWaitingTime) / terminatedProcessesCount;
    } else {
      avgTurnAroundTime[c] = 0.0;
      avgWaitingTime[c] = 0.0;
    }

    if (currentTick > 0) {
      cpuUtilisation[c] = (static_cast<double>(busyTicks) / currentTick) * 100;
    } else {
      cpuUtilisation[c] = 0.0;
    }

    preemptionCheck[c] = preemptedEnteriesCount;
  }

  cout << "\n--- Scheduler Comparison ---\n";
  cout << left << fixed << setprecision(2);
  cout << setw(28) << "Scheduler Name" << setw(22)
       << scheduler1->getSchedulerName() << setw(22)
       << scheduler2->getSchedulerName() << endl;
  cout << setw(28) << "Average Waiting Time" << setw(22) << avgWaitingTime[0]
       << setw(22) << avgWaitingTime[1] << endl;
  cout << setw(28) << "Average Turnaround Time" << setw(22)
       << avgTurnAroundTime[0] << setw(22) << avgTurnAroundTime[1] << endl;
  cout << setw(28) << "CPU Utilisation (%)" << setw(22) << cpuUtilisation[0]
       << setw(22) << cpuUtilisation[1] << endl;
  cout << setw(28) << "Preemptions" << setw(22) << preemptionCheck[0]
       << setw(22) << preemptionCheck[1] << endl;

  resetSimulation();
  activeScheduler = currentScheduler;
}