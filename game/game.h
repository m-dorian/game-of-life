#ifndef GAME
#define GAME
#include <SDL3/SDL.h>
#include <vector>

static constexpr int SCREEN_WIDTH = 1280; 
static constexpr int SCREEN_HEIGHT = 720;
static constexpr int CELL_SIZE = 10;
static constexpr int COLS = SCREEN_WIDTH / CELL_SIZE; 
static constexpr int ROWS = SCREEN_HEIGHT / CELL_SIZE;  
class Game 
{ 
    public: 
        bool init(); 
        void kill(); 
        void createGrid();
        void step();
        bool loop(); 
        unsigned countNeighbors(int row, int col);
    private: 
        SDL_Window* window = NULL;
        SDL_Renderer* renderer = NULL;
        bool paused = false;
        std::vector<uint8_t>currentState;
        std::vector<uint8_t>nextState;
        
}; 

#endif