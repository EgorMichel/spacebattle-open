// This is your Bot. 

#include "Bot.hpp"
#include <array>
#include <cstdlib>

class MyBot : public Bot {
private:
    // For shooting strategy
    int currentX;
    int currentY;
    bool huntMode;
    std::array<std::array<bool, FIELD_SIZE>, FIELD_SIZE> shotGrid;
    
    // Stack for targeting mode (when we hit a ship)
    struct Target {
        int x, y;
        int dx, dy;  // direction we're exploring
    };
    std::array<Target, 20> targetStack;
    int stackTop;
    
public:
    MyBot();
    virtual ~MyBot() override;
    virtual void deploy(Field& field) override;
    virtual Point shoot(ShotResult previousShot) override;
};