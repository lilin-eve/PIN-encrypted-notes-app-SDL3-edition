#pragma once
#include <SDL3/SDL.h>
#include <SDL3_ttf/SDL_ttf.h>
#include <tuple>


namespace SearchUserVals {

    inline bool newUser{false};

    inline bool gotName{false};

    inline size_t currentUserNum{};

    inline std::string currentUser{};

    //  inline bool changedName{false};

    inline size_t currentUserTotal{};

    inline size_t verifyUserTotal{};

}
