#pragma once

#include <string>
#include <vector>
#include "custom-types/coroutine.hpp"
#include "song-details/SongDetails.hpp"
#include "song-details/Data/Song.hpp"
#include "GlobalNamespace/BeatmapCharacteristic.hpp"

namespace BetterSongList::SongDetails {
    bool get_isAvailable();
    bool get_finishedInitAttempt();
    bool get_attemptedToInit();
    
    bool CheckAvailable();
    std::string GetUnavailabilityReason();
    SongDetailsCache::SongDetails * get_songDetails();
    void Init();

    SongDetailsCache::MapCharacteristic StringToBeatStarCharacteristics(std::string_view serializedName);
    std::string BeatmapCharacteristicToString(GlobalNamespace::BeatmapCharacteristic char_);
    SongDetailsCache::MapCharacteristic BeatmapCharacteristicToBeatStarCharacteristic(GlobalNamespace::BeatmapCharacteristic char_);
}