#include "Scheduler.h"

#include <iostream>
#include <string>

#include "Process.h"
#include "ReadyQueue.h"

using namespace std;

int Scheduler::totalSchedulers = 0;

// Creates a scheduler with default details.
Scheduler::Scheduler() : schedulerId(0), name("UNKNOWN"), description("NONE") {
  totalSchedulers++;
}

// Creates a scheduler with the supplied details.
Scheduler::Scheduler(int id, string name, string description)
    : schedulerId(id), name(name), description(description) {
  totalSchedulers++;
}

// Allows derived schedulers to be deleted through a base pointer.
Scheduler::~Scheduler() {}

// The base scheduler uses non-preemptive scheduling by default.
bool Scheduler::isPreemptive() const { return false; }

// Returns the scheduler ID.
int Scheduler::getSchedulerId() const { return schedulerId; }

// Returns the scheduler name.
string Scheduler::getSchedulerName() const { return name; }

// Returns the scheduler description.
string Scheduler::getSchedulerDescription() const { return description; }

// Changes the scheduler ID.
void Scheduler::setSchedulerId(int id) { schedulerId = id; }

// Changes the scheduler name.
void Scheduler::setSchedulerName(string name) { this->name = name; }

// Changes the scheduler description.
void Scheduler::setSchedulerDescription(string description) {
  this->description = description;
}

// Returns the number of scheduler objects counted so far.
int Scheduler::getTotalSchedulers() { return totalSchedulers; }
