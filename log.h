// Log.h
#ifndef LOG_H
#define LOG_H
#include <iostream>
class Logger {
public:
  Logger() = default;
  void log(const std::string& msg) { std::cout << msg << std::endl; }
};
#endif
