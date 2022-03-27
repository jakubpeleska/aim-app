#ifndef __TIMER_HPP__
#define __TIMER_HPP__

#include <chrono>

using namespace std::chrono;

class CTimer {
public:
  void Start();
  void Stop() ;
  double GetSecs();
  double GetMili();
  double GetMicro();
  double GetNano();
private:
  time_point<system_clock> _startTime;
  time_point<system_clock> _endTime;
};

#endif // __TIMER_HPP__
