#include "hooking.hpp"
#include "beatsaber-hook/utils.hpp"
#include "Patches/HookFilterClear.hpp"
#include "Patches/HookSelectedCollection.hpp"
#include "Patches/RestoreLevelSelection.hpp"

#include "GlobalNamespace/LevelFilteringNavigationController.hpp"

// from HookSelectedCollection
MAKE_AUTO_HOOK_MATCH(LevelFilteringNavigationController_UpdateSecondChildControllerContent, &GlobalNamespace::LevelFilteringNavigationController::UpdateSecondChildControllerContent, void, GlobalNamespace::LevelFilteringNavigationController* self, GlobalNamespace::SelectLevelCategoryViewController::LevelCategory levelCategory) {
    BetterSongList::Hooks::HookSelectedCollection::LevelFilteringNavigationController_UpdateSecondChildControllerContent_Prefix(levelCategory);
    // 1.47 inlines ResetAllFilterSettings here for All and Favorites, so
    // ResetOptionFilterSettings runs directly during category setup.
    using BetterSongList::Hooks::HookFilterClear;
    const bool previous = HookFilterClear::changingCategory;
    i2c::on_scope_exit restore([previous] { HookFilterClear::changingCategory = previous; });
    HookFilterClear::changingCategory = true;
    LevelFilteringNavigationController_UpdateSecondChildControllerContent(self, levelCategory);
}

// from RestoreLevelSelection
MAKE_AUTO_HOOK_MATCH(LevelFilteringNavigationController_ShowPacksInSecondChildController, &GlobalNamespace::LevelFilteringNavigationController::ShowPacksInSecondChildController, void, GlobalNamespace::LevelFilteringNavigationController* self, System::Collections::Generic::IReadOnlyList_1<::GlobalNamespace::BeatmapLevelPack*>* beatmapLevelPacks) {
    BetterSongList::Hooks::RestoreLevelSelection::LevelFilteringNavigationController_ShowPacksInSecondChildController_Prefix(self, self->_levelPackIdToBeSelectedAfterPresent);
    LevelFilteringNavigationController_ShowPacksInSecondChildController(self, beatmapLevelPacks);
}
