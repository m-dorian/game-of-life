 #include "../cell/cell.h"
 #include "game.h" 
 #include <vector>
#include <iostream>

bool Game::init() 
{ 
    if(SDL_Init(SDL_INIT_EVERYTHING) < 0) 
    {
        std::cout << "Error initializing SDL: " << SDL_GetError() << std::endl; 
        return false; 
    }
    window = SDL_CreateWindow("Game of Life", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 1280, 720, SDL_WINDOW_SHOWN); 
    if(window == 0) 
    { 
        std::cout << "Error creating window: " << SDL_GetError() << std::endl; 
        return false; 
    }
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if(renderer == 0) 
    {  
        std::cout << "Error creating renderer: " << SDL_GetError() << std::endl; 
        return false; 
    }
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
        int x = 0;
        int y = 0;
        int i = 0;
        while( i < ROWS)
        {     
                currentState[i] = (rand() % 4 == 2);
                x += 10; 
                if(x == SCREEN_WIDTH) 
                { 
                    y += 10; 
                    x = 0;
                    i++;
                }
        }
}


bool Game::loop() 
{   
    SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0 );
    SDL_RenderClear(renderer);
    SDL_Event event; 
    while(SDL_PollEvent(&event) != 0) 
    {   
        if(event.type == SDL_QUIT)
        { 
            return false;
        }
    } 
    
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
   //Update window with current status of cells; 
     for(int i = 0; i < ROWS; i++) 
       {
        for(int j = 0; j < COLS; j++) 
        {
            SDL_Rect rect = { i, j, 10, 10};
            if(currentState[i * COLS + j]) 
            { 
                SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0);        
                SDL_RenderDrawRect(renderer, &rect);
                SDL_SetRenderDrawColor( renderer, 255, 255, 255, 255);
                SDL_RenderFillRect(renderer, &rect);
            }
            else 
            { 
                SDL_SetRenderDrawColor( renderer, 0, 0, 0, 0);        
                SDL_RenderDrawRect(renderer, &rect);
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

