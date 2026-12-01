
 #include "game.h" 
 #include <vector>
#include <iostream>

bool Game::init() 
{ 
    if(SDL_Init(SDL_INIT_VIDEO) < 0) 
    {
        std::cout << "Error initializing SDL: " << SDL_GetError() << std::endl; 
        return false; 
    }
    window = SDL_CreateWindow("Game of Life", SCREEN_WIDTH, SCREEN_HEIGHT, 0); 
    if(window == 0) 
    { 
        std::cout << "Error creating window: " << SDL_GetError() << std::endl; 
        return false; 
    }
    renderer = SDL_CreateRenderer(window, nullptr);
    if(renderer == 0) 
    {  
        std::cout << "Error creating renderer: " << SDL_GetError() << std::endl; 
        return false; 
    }
    SDL_SetRenderVSync(renderer, 1);
    return true;
}
void Game::kill() 
{   
    SDL_DestroyWindow(window); 
    SDL_DestroyRenderer(renderer);
    SDL_Quit();
}
void Game::createGrid()
{       
    currentState.assign(ROWS * COLS, 0);
    nextState.assign(ROWS * COLS, 0);
    for (auto& cell : currentState)
        cell = (rand() % 4 == 2);
}


void Game::step() 
{
    for(int i = 0; i < ROWS; i++) 
    {
        for(int j = 0; j < COLS; j++) 
        {
            int n = countNeighbors(i, j);
            bool alive = currentState[i * COLS + j];
            nextState[i * COLS + j] = alive ? (n == 2 || n == 3) : (n == 3);
        }
    }
    std::swap(currentState, nextState);
}
bool Game::loop() 
{   
    SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0 );
    SDL_RenderClear(renderer);
    SDL_Event event; 
    while(SDL_PollEvent(&event) != 0) 
    {   
        if(event.type == SDL_EVENT_QUIT)
        { 
            return false;
        }
        else if(event.type == SDL_EVENT_KEY_DOWN)
        {
            if(event.key.key == SDLK_SPACE) 
            {
                paused = !paused;
            }
        }
    } 
    if(!paused)
        step();
   //Update window with current status of cells; 
     for(int i = 0; i < ROWS; i++) 
       {
        for(int j = 0; j < COLS; j++) 
        {
            SDL_FRect rect = { (float)j * CELL_SIZE, (float)i * CELL_SIZE, CELL_SIZE, CELL_SIZE};
            if(currentState[i * COLS + j]) 
            { 
                SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0);        
                SDL_RenderRect(renderer, &rect);
                SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255);
                SDL_RenderFillRect(renderer, &rect);
            }
            else 
            { 
                SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0);        
                SDL_RenderRect(renderer, &rect);
                SDL_SetRenderDrawColor( renderer, 0, 0, 100, 0);
                SDL_RenderFillRect(renderer, &rect);
            }
    }
       }
    SDL_RenderPresent(renderer);
    return true; 
}


unsigned Game::countNeighbors(int row, int col)
{ 
    int count = 0;
    for (int dr = -1; dr <= 1; dr++) {
        for (int dc = -1; dc <= 1; dc++) {
            if (dr == 0 && dc == 0) continue;
            int r = row + dr, c = col + dc;
            if (r < 0 || r >= ROWS || c < 0 || c >= COLS) continue;
            if (currentState[r * COLS + c]) count++;
        }
    }
    return count;

}

