#include "timer.hpp"

void CTimer::Start() { _startTime = system_clock::now(); }

void CTimer::Stop() { _endTime = system_clock::now(); }

double CTimer::GetNano() {
  return duration_cast<nanoseconds>(_endTime - _startTime).count();
}

double CTimer::GetMicro() {
  return duration_cast<nanoseconds>(_endTime - _startTime).count() / 1000.0;
}

double CTimer::GetMili() {
  return duration_cast<nanoseconds>(_endTime - _startTime).count() / 1000000.0;
}

double CTimer::GetSecs() {
  return duration_cast<nanoseconds>(_endTime - _startTime).count() /
         1000000000.0;
}
