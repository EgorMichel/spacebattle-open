#ifndef PROFILER
#define PROFILER

#include "Field.hpp"
#include <string>

using std::string;

class Bot;

template <typename T>
class Profiler {
public:
    struct Result
    {
        T round_ticks;
        T turns;
    };
    Result SwitchModes();
    string get_status();
protected:
    virtual void Log(Field& field) = 0;
    virtual void PrintField(const Field& field) = 0;
    void PrintResult(Result res);
    virtual void drop();

    virtual Result AShootsD(Bot& Attacker, const Bot& Defender);

    string status;
};

#endif 
