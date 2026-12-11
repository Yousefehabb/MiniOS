#include "Process.h"

#include <iostream>
#include <string>

#include "Enums.h"

using namespace std;

// Creates a process with default values.
Process::Process()
    : processId(0),
      name("NONE"),
      arrivalTime(0),
      burstTime(1),
      priority(10),
      memoryKB(16),
      processClass(ProcessClass::INTERACTIVE)
{
  remainingTime = burstTime;
  originalPriority = priority;
  state = ProcessState::NEW;
  finishTime = -1;
  lastPriorityChangeTick = arrivalTime;
}

// Creates a process using the values supplied by the user.
Process::Process(int id, string name, int arrivalTime, int burstTime,
                 int priority, int memory, ProcessClass processClass)
    : processId(id),
      name(name),
      arrivalTime(arrivalTime),
      burstTime(burstTime),
      priority(priority),
      memoryKB(memory),
      processClass(processClass)
{
  remainingTime = burstTime;
  originalPriority = priority;
  state = ProcessState::NEW;
  finishTime = -1;
  lastPriorityChangeTick = arrivalTime;
}

// Changes the state only when the transition is allowed.
bool Process::setState(ProcessState nextState)
{
  if ((state == ProcessState::NEW && nextState == ProcessState::READY) ||
      (state == ProcessState::READY && nextState == ProcessState::RUNNING) ||
      (state == ProcessState::RUNNING && nextState == ProcessState::READY) ||
      (state == ProcessState::RUNNING &&
       nextState == ProcessState::TERMINATED))
  {
    state = nextState;
    return true;
  }
  else
  {
    cout << "\nERROR: TRANSITION IS INVALID" << endl;
    return false;
  }
}

// Uses one tick of the process's remaining run time.
void Process::runOneTick()
{
  if (remainingTime > 0)
  {
    remainingTime -= 1;
  }
}

// Improves the priority and records when the boost happened.
void Process::boostPriority(int step, int tick)
{
  if ((priority - step) >= 1)
  {
    priority = priority - step;
    lastPriorityChangeTick = tick;
  }
  else
  {
    priority = 1;
    lastPriorityChangeTick = tick;
    cout << "\nERROR: Invalid Step (Priority Boosted to 1)" << endl;
  }
}

// Calculates turnaround time for a process that has finished.
int Process::calculateTurnaround() const
{
  if (state == ProcessState::TERMINATED)
  {
    return finishTime - arrivalTime;
  }
  else
  {
    return -1;
  }
}

// Calculates waiting time for a process that has finished.
int Process::calculateWaiting() const
{
  if (state != ProcessState::TERMINATED)
  {
    return -1;
  }
  return (finishTime - arrivalTime) - burstTime;
}

// Restores the process to its state before the simulation.
void Process::reset()
{
  state = ProcessState::NEW;
  remainingTime = burstTime;
  priority = originalPriority;
  lastPriorityChangeTick = arrivalTime;
  finishTime = -1;
}

// Prints the process's current details.
void Process::displayProcess() const
{
  cout << "\nProcess Info: " << endl;
  cout << "Name: " << name << endl;
  cout << "ID: " << processId << endl;
  cout << "State: " << processStateToString(state) << endl;
  cout << "Priority: " << priority << endl;
  cout << "Arrival Time: " << arrivalTime << endl;
  cout << "Burst Time: " << burstTime << endl;
  cout << "Remaining Time: " << remainingTime << endl;
  cout << "Memory in KB: " << memoryKB << endl;
  cout << "Class: " << processClassToString(processClass) << endl;
}

// Changes the process name.
void Process::setName(string nm) { name = nm; }

// Changes the current priority.
void Process::setPriority(int pr) { priority = pr; }

// Changes the memory assigned to the process.
void Process::setMemory(int me) { memoryKB = me; }

// Changes the process class.
void Process::setProcessClass(ProcessClass Pc) { processClass = Pc; }

// Stores the tick when the process finished.
void Process::setFinishTime(int finishTime) { this->finishTime = finishTime; }

// Returns the process ID.
int Process::getProcessId() const { return processId; }

// Returns the process name.
string Process::getProcessName() const { return name; }

// Returns the process arrival tick.
int Process::getArrivalTime() const { return arrivalTime; }

// Returns the total run time needed by the process.
int Process::getBurstTime() const { return burstTime; }

// Returns how much run time the process still needs.
int Process::getRemainingTime() const { return remainingTime; }

// Returns the current priority.
int Process::getPriority() const { return priority; }

// Returns the priority saved when the process was created.
int Process::getOriginalPriority() const { return originalPriority; }

// Returns the process's memory use in KB.
int Process::getMemoryKB() const { return memoryKB; }

// Returns the process class.
ProcessClass Process::getProcessClass() const { return processClass; }

// Returns the current process state.
ProcessState Process::getState() const { return state; }

// Returns the process finish tick.
int Process::getFinishTime() const { return finishTime; }

// Returns the tick of the last priority change.
int Process::getLastPriorityChangeTick() const
{
  return lastPriorityChangeTick;
}
