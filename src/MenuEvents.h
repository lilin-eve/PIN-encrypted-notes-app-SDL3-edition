#pragma once
#include <SDL3/SDL.h>
#include <array>

//  void menuPause( const int& pauseCount );

namespace MenuEvents {

    inline bool queryVaultOpen{false};

    inline bool confirmRenderMenu{false};
    inline bool confirmMax1{false};
    inline size_t menuNum{0};
    inline size_t lastMenuOpen{0};
    inline int checkMenuOpenCount{0};

    inline std::array<bool, 6> menuFlip{ true, false, false, false, false, false };

    const inline Uint32 OPEN_MAIN_MENU{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_MAIN_MENU{ SDL_RegisterEvents(1) };

    const inline Uint32 OPEN_SEARCH_USER{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_SEARCH_USER{ SDL_RegisterEvents(1) };
    
    const inline Uint32 OPEN_CHECK_PIN{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_CHECK_PIN{ SDL_RegisterEvents(1) };

    const inline Uint32 OPEN_USER_VAULT{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_USER_VAULT{ SDL_RegisterEvents(1) };

    const inline Uint32 OPEN_GLOBAL_SETTINGS{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_GLOBAL_SETTINGS{ SDL_RegisterEvents(1) };

    const inline Uint32 OPEN_USER_SETTINGS{ SDL_RegisterEvents(1) };
    const inline Uint32 CLOSE_USER_SETTINGS{ SDL_RegisterEvents(1) };

    const inline Uint32 END_PAUSE{ SDL_RegisterEvents(1) };

    //  inline int pauseCount{5};

    inline double pauseDuration{3.0};

    inline Uint64 startTicks{};

    inline double ticksPerSec{};

    inline bool startPause{false};

    const inline std::array<Uint32, 7> menuEvents{ OPEN_MAIN_MENU, OPEN_SEARCH_USER, OPEN_CHECK_PIN, OPEN_USER_VAULT, OPEN_GLOBAL_SETTINGS, OPEN_USER_SETTINGS, END_PAUSE };

    inline void switchMenu( const SDL_Event& event ){

        if ( event.type == OPEN_MAIN_MENU ){
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 0 ){
                    menuFlip[i] = true;
                }
                else {
                    menuFlip[i] = false;
                }
            }
        }
        else if ( event.type == OPEN_SEARCH_USER ){
            std::cout << "search user event received. " << std::endl;
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 1 ){
                    menuFlip[i] = true;
                }
                else{
                    menuFlip[i] = false;
                }

            }
        }
        else if ( event.type == OPEN_CHECK_PIN ){
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 2 ){
                    menuFlip[i] = true;
                }
                else {
                    menuFlip[i] = false;
                }
            }
        }
        else if ( event.type == OPEN_USER_VAULT ) {
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 3 ){
                    menuFlip[i] = true;
                }
                else {
                    menuFlip[i] = false;
                }
            }
        }
        else if ( event.type == OPEN_GLOBAL_SETTINGS ){
            std::cout << "Global settings event received." << std::endl;
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 4 ){
                    menuFlip[i] = true;
                }
                else {
                    menuFlip[i] = false;
                }
            }    
        }
        else if ( event.type == OPEN_USER_SETTINGS ){
            for ( size_t i = 0; i < menuFlip.size(); i++ ){
                if ( i == 5 ){
                    menuFlip[i] = true;
                }
                else {
                    menuFlip[i] = false;
                }
            }
        }

    }

    inline void menuPause(){

        //  const Uint64 startTicks{SDL_GetPerformanceCounter()};
        //  const double ticksPerSec{ static_cast<double>(SDL_GetPerformanceFrequency()) };
        if ( !startPause ){
            startTicks = SDL_GetPerformanceCounter();
            ticksPerSec = static_cast<double>(SDL_GetPerformanceFrequency());
            startPause = true;
        }

        const double elapsedSecs{ (SDL_GetPerformanceCounter() - startTicks) / ticksPerSec };

        if ( elapsedSecs < pauseDuration ){
            return;
        }
        else {
            startPause = false;
            SDL_Event endPause{ .type = END_PAUSE };
            SDL_PushEvent(&endPause);
        }

    }

}
