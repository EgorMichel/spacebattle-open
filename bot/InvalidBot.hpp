#ifndef INVALIDBOT
#define INVALIDBOT

#include"Bot.hpp"
#include <iostream>
#include <vector>

using std::vector;

class InvalidBot : public Bot {
    static int counter;
    static vector<int> moves;
public:
    virtual ~InvalidBot();
    virtual void deploy(Field& field);
    virtual Point<int> shoot(ShotResult previousShot);
};

#endif
