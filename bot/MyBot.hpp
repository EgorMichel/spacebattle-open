#ifndef MYBOT
#define MYBOT

#include "Bot.hpp"
#include <vector>
#include <random>

using std::vector;

class MyBot : public Bot {
private:
    static vector<Point<int>> targets;
    static bool hunting;
    static Point<int> lastHit;
    static Point<int> shipDirection;
    
    void placeShip(Field& field, int x, int y, int width, int height);
    bool canPlaceShip(const Field& field, int x, int y, int width, int height);
    
public:
    virtual ~MyBot();
    virtual void deploy(Field& field);
    virtual Point<int> shoot(ShotResult previousShot);
};

#endif
