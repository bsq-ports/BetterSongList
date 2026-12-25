#pragma once

#include "GlobalNamespace/LevelSearchViewController.hpp"
namespace BetterSongList::Hooks {
    class HookFilterClear {
        public:
            static inline thread_local bool changingCategory = false;
            static void LevelSearchViewController_ResetFilter_Prefix();
    };
}
