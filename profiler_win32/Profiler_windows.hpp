#ifndef PROFILER_WIN
#define PROFILER_WIN

#include"../engine/Profiler.hpp"

class Profiler_windows : public Profiler {
private:
    void Log(Field& field);
    void PrintField(const Field& field);
};

#endif 
