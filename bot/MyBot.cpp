#include "MyBot.hpp"
#include <cstdlib>

// Constructor - initialize hunting grid and targeting stack
MyBot::MyBot() : currentX(0), currentY(0), huntMode(true), stackTop(-1) {
    for (int i = 0; i < FIELD_SIZE; i++) {
        for (int j = 0; j < FIELD_SIZE; j++) {
            shotGrid[i][j] = false;
        }
    }
}

// Destructor
MyBot::~MyBot() {}

// Deploy ships on the field
// Fleet composition:
// - 4 ships 1x1
// - 3 ships 2x1
// - 2 ships 3x1
// - 1 ship 4x1
// - 1 ship 2x2 (small bun)
// - 1 ship 3x2 (big bun)
void MyBot::deploy(Field& field) {
    // Initialize field with empty cells
    for (int i = 0; i < FIELD_SIZE; i++) {
        for (int j = 0; j < FIELD_SIZE; j++) {
            field[i][j] = 'o';
        }
    }
    
    // Place ships with proper spacing (at least one cell between ships)
    // Using a simple deterministic placement strategy
    
    // Place 4x1 ship horizontally at row 0, cols 1-4
    for (int j = 1; j <= 4; j++) {
        field[0][j] = 's';
    }
    
    // Place 3x2 ship (big bun) at rows 3-5, cols 10-11
    for (int i = 3; i <= 5; i++) {
        for (int j = 10; j <= 11; j++) {
            field[i][j] = 's';
        }
    }
    
    // Place 2x2 ship (small bun) at rows 7-8, cols 2-3
    for (int i = 7; i <= 8; i++) {
        for (int j = 2; j <= 3; j++) {
            field[i][j] = 's';
        }
    }
    
    // Place first 3x1 ship horizontally at row 2, cols 6-8
    for (int j = 6; j <= 8; j++) {
        field[2][j] = 's';
    }
    
    // Place second 3x1 ship horizontally at row 10, cols 0-2
    for (int j = 0; j <= 2; j++) {
        field[10][j] = 's';
    }
    
    // Place first 2x1 ship horizontally at row 12, cols 5-6
    for (int j = 5; j <= 6; j++) {
        field[12][j] = 's';
    }
    
    // Place second 2x1 ship horizontally at row 9, cols 11-12
    for (int j = 11; j <= 12; j++) {
        field[9][j] = 's';
    }
    
    // Place third 2x1 ship horizontally at row 11, cols 8-9
    for (int j = 8; j <= 9; j++) {
        field[11][j] = 's';
    }
    
    // Place four 1x1 ships with spacing
    field[1][12] = 's';   // isolated
    field[4][0] = 's';    // isolated
    field[8][6] = 's';    // isolated
    field[5][8] = 's';    // isolated - moved from 6,12 to avoid conflict with 3x2 ship
}

// Shoot at the enemy field
// Strategy: Hunt mode (parity-based search) + Target mode (finish off hit ships)
Point MyBot::shoot(ShotResult previousShot) {
    // Handle special cases
    if (previousShot == WIN || previousShot == FIRST_TURN) {
        // Reset state for new game
        currentX = 0;
        currentY = 0;
        huntMode = true;
        stackTop = -1;
        for (int i = 0; i < FIELD_SIZE; i++) {
            for (int j = 0; j < FIELD_SIZE; j++) {
                shotGrid[i][j] = false;
            }
        }
    }
    
    // If we got a HIT or KILL, we need to target adjacent cells
    if (previousShot == HIT || previousShot == KILL) {
        huntMode = false;
        
        // If it was a KILL, we need to mark all surrounding cells as shot
        // But for simplicity, we'll just continue with the stack
        
        // Try to pop from stack and continue targeting
        while (stackTop >= 0) {
            Target t = targetStack[stackTop];
            int nx = t.x + t.dx;
            int ny = t.y + t.dy;
            
            // Check if this cell is valid and not yet shot
            if (nx >= 0 && nx < FIELD_SIZE && ny >= 0 && ny < FIELD_SIZE && !shotGrid[nx][ny]) {
                shotGrid[nx][ny] = true;
                
                // Update direction for next iteration (try next direction)
                stackTop--;
                
                // Push remaining directions onto stack
                // We try in order: up, right, down, left
                if (t.dx == 0 && t.dy == -1) {
                    // Was going up, now try right
                    targetStack[++stackTop] = {t.x, t.y, 1, 0};
                } else if (t.dx == 1 && t.dy == 0) {
                    // Was going right, now try down
                    targetStack[++stackTop] = {t.x, t.y, 0, 1};
                } else if (t.dx == 0 && t.dy == 1) {
                    // Was going down, now try left
                    targetStack[++stackTop] = {t.x, t.y, -1, 0};
                }
                // If was going left, we've exhausted all directions
                
                return Point(nx, ny);
            }
            stackTop--;
        }
        
        // Stack exhausted, go back to hunt mode
        huntMode = true;
    }
    
    // Hunt mode: use parity pattern (checkerboard) to find ships efficiently
    // Only shoot at cells where (x + y) % 2 == 0 initially
    // This guarantees hitting any ship of size >= 2
    
    for (int startOffset = 0; startOffset < 2; startOffset++) {
        for (int x = 0; x < FIELD_SIZE; x++) {
            for (int y = 0; y < FIELD_SIZE; y++) {
                // Check parity based on current hunt phase
                if (((x + y) % 2) != startOffset) {
                    continue;
                }
                
                if (!shotGrid[x][y]) {
                    shotGrid[x][y] = true;
                    
                    // If we're in hunt mode and this might be a hit, prepare targeting
                    if (huntMode) {
                        // Prepare stack for potential targeting
                        // Try directions: up, right, down, left
                        stackTop = -1;
                        targetStack[++stackTop] = {x, y, -1, 0};  // up
                        targetStack[++stackTop] = {x, y, 0, 1};   // right  
                        targetStack[++stackTop] = {x, y, 1, 0};   // down
                        // left will be tried implicitly
                    }
                    
                    return Point(x, y);
                }
            }
        }
    }
    
    // Fallback: shoot anywhere not yet shot
    for (int x = 0; x < FIELD_SIZE; x++) {
        for (int y = 0; y < FIELD_SIZE; y++) {
            if (!shotGrid[x][y]) {
                shotGrid[x][y] = true;
                return Point(x, y);
            }
        }
    }
    
    // Should never reach here, but return something valid
    return Point(0, 0);
}
