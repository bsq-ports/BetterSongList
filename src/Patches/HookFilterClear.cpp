#include "Patches/HookFilterClear.hpp"

#include "UI/FilterUI.hpp"

namespace BetterSongList::Hooks {
    void HookFilterClear::LevelSearchViewController_ResetFilter_Prefix() {
        if (!changingCategory) FilterUI::SetFilter("", false, false);
    }
}
