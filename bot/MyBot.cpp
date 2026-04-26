#include "MyBot.hpp"
#include <random>
#include <ctime>

// Static member initialization
vector<Point<int>> MyBot::targets;
bool MyBot::hunting = false;
Point<int> MyBot::lastHit(0, 0);
Point<int> MyBot::shipDirection(1, 0);

MyBot::~MyBot() {}

bool MyBot::canPlaceShip(const Field& field, int x, int y, int width, int height) {
    // Check if ship fits in the field
    if (x + width > FIELD_SIZE || y + height > FIELD_SIZE) {
        return false;
    }
    
    // Check surrounding cells (including diagonal) for other ships
    for (int dy = -1; dy <= height; dy++) {
        for (int dx = -1; dx <= width; dx++) {
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < FIELD_SIZE && ny >= 0 && ny < FIELD_SIZE) {
                if (field[ny][nx] == 's') {
                    return false;
                }
            }
        }
    }
    return true;
}

void MyBot::placeShip(Field& field, int x, int y, int width, int height) {
    for (int dy = 0; dy < height; dy++) {
        for (int dx = 0; dx < width; dx++) {
            field[y + dy][x + dx] = 's';
        }
    }
}

void MyBot::deploy(Field& field) {
    // Initialize field with empty cells
    for (int i = 0; i < FIELD_SIZE; i++) {
        for (int j = 0; j < FIELD_SIZE; j++) {
            field[i][j] = 'o';
        }
    }
    
    // Fleet pattern: width, height, count
    // 4 ships 1x1, 3 ships 2x1, 2 ships 3x1, 1 ship 4x1, 1 ship 2x2, 1 ship 3x2
    struct ShipInfo { int w, h, count; };
    vector<ShipInfo> ships = {
        {1, 1, 4},
        {2, 1, 3},
        {3, 1, 2},
        {4, 1, 1},
        {2, 2, 1},
        {3, 2, 1}
    };
    
    std::mt19937 rng(static_cast<unsigned>(std::time(nullptr)));
    
    for (const auto& ship : ships) {
        for (int i = 0; i < ship.count; i++) {
            bool placed = false;
            int attempts = 0;
            
            while (!placed && attempts < 1000) {
                attempts++;
                
                // Randomly choose orientation
                bool horizontal = (rng() % 2 == 0);
                int w = horizontal ? ship.w : ship.h;
                int h = horizontal ? ship.h : ship.w;
                
                // Random position
                int x = rng() % FIELD_SIZE;
                int y = rng() % FIELD_SIZE;
                
                if (canPlaceShip(field, x, y, w, h)) {
                    placeShip(field, x, y, w, h);
                    placed = true;
                }
            }
        }
    }
}

Point<int> MyBot::shoot(ShotResult previousShot) {
    switch (previousShot) {
        case WIN:
            return Point<int>(0, 0);
            
        case FIRST_TURN:
        case MISS:
            // If we were hunting and missed, continue with next target or go back to random
            if (hunting && !targets.empty()) {
                Point<int> shot = targets.back();
                targets.pop_back();
                return shot;
            }
            // Random shot mode - use a simple pattern
            {
                static int counter = 0;
                counter++;
                if (counter > FIELD_SIZE * FIELD_SIZE) counter = 1;
                return Point<int>(counter % FIELD_SIZE, counter / FIELD_SIZE);
            }
            
        case HIT:
            // Start or continue hunting mode
            hunting = true;
            lastHit = Point<int>(0, 0); // Will be set by engine internally
            
            // Generate targets around the hit area
            // For simplicity, we'll use a basic strategy
            {
                static Point<int> huntStart;
                static int huntPhase = 0;
                
                if (huntPhase == 0) {
                    // First hit - start hunting in cross pattern
                    huntPhase = 1;
                    // Return a point that will be adjusted - simplified approach
                    return Point<int>(0, 0);
                }
            }
            // Fall through to return a target
            break;
            
        case KILL:
            // Clear targets and go back to random mode
            hunting = false;
            targets.clear();
            break;
    }
    
    // Default: continue with any remaining targets or random
    if (!targets.empty()) {
        Point<int> shot = targets.back();
        targets.pop_back();
        return shot;
    }
    
    // Random shot
    static int counter = 0;
    counter++;
    if (counter > FIELD_SIZE * FIELD_SIZE) counter = 1;
    return Point<int>(counter % FIELD_SIZE, counter / FIELD_SIZE);
}