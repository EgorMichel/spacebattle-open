#include "Profiler.hpp"
#include "TypesAndConsts.hpp"
#include "Engine.hpp"

#include "../bot/MyBot.hpp"
#include "../bot/InvalidBot.hpp"

#include <iostream>
#include <fstream>
#include <array>
#include <ctime>

using std::array;
using std::cout;
using std::cin;
using std::endl;
using std::string;
using std::fstream;

template <typename T>
void Profiler<T>::PrintResult(Result res)
{
    
}

template <typename T>
string Profiler<T>::get_status()
{
    return status;
}

template <typename T>
void Profiler<T>::drop() {}

template <typename T>
Profiler<T>::Result Profiler<T>::AShootsD(Bot& attacker, const Bot& defender)
{
    Field field;

    Engine& eng = Engine::get_engine();
    eng.setFromDeploy(defender);
    ShotResult prevShot = FIRST_TURN;

    drop(); 
    PrintField(eng.getField());

    int turns = 0;

    Result result;

    auto clStart_round = clock();    
    while(prevShot != WIN and turns < FIELD_SIZE * FIELD_SIZE)
    {
        auto shot = attacker.shoot(prevShot);
        prevShot = eng.makeShot(shot);

        drop();
        PrintField(eng.getField());

        turns++;
        Log(eng.getField());
    }
    auto clEnd_round = clock();   
    
    result.round_ticks = clEnd_round - clStart_round;
    result.turns = turns;

    return result;
}

template <typename T>
Profiler<T>::Result Profiler<T>::SwitchModes()
{
    int mode;
    cout << "\nEnter mode number: " << endl;
    cout << "// Enter 0 for list of modes //\n" << endl;
    cin >> mode;
    switch (mode)
    {
        case 0:
        {
            cout << "1 - Your bot shoots down invalidbot's field" << endl;
            cout << "2 - Invalidbot shoots down your field" << endl;
            cout << "3 - Your bot shoots down your field" << endl;
            return SwitchModes();
        }
        case 1:
        {
            MyBot<Field, Point> attacker;
            InvalidBot defender;
            attacker >> status;
            return AShootsD(attacker,defender);
        }
        case 2:
        {
            InvalidBot attacker;
            MyBot<Field, Point> defender;
            defender >> status;
            return AShootsD(attacker,defender);
        }
        case 3:
        {
            MyBot<Field, Point> attacker;
            MyBot<Field, Point> defender;
            attacker >> status;
            defender >> status;
            return AShootsD(attacker,defender);
        }
        default:
        {
            cout << "Wrong mode" << endl;
            Result result;
            result.round_ticks = 0;
            result.turns = 0;
            return result;
        }
    }
}

template class Profiler<char>;