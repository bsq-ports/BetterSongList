#include "Utils/ConfigWriteQueue.hpp"
#include "Utils/FileUtils.hpp"

#include <cassert>
#include <filesystem>
#include <fstream>
#include <future>
#include <iostream>
#include <vector>
#include <unistd.h>

int main() {
    using BetterSongList::FileUtils::ConfigWriteQueue;
    auto caller = std::this_thread::get_id();
    std::promise<void> entered;
    std::promise<void> unblock;
    auto gate = unblock.get_future().share();
    std::vector<std::string> saved;
    {
        ConfigWriteQueue queue([&](auto const&, auto const& contents) {
            assert(std::this_thread::get_id() != caller);
            if (saved.empty()) {
                entered.set_value();
                gate.wait();
            }
            saved.push_back(contents);
        });
        queue.Enqueue("config", "initial");
        entered.get_future().wait();
        // Enqueue continues while the simulated fsync is blocked. Only one
        // pending complete snapshot remains, so older selections cannot win.
        for (int i = 0; i < 1000; ++i) queue.Enqueue("config", std::to_string(i));
        unblock.set_value();
    }
    assert((saved == std::vector<std::string>{"initial", "999"}));

    auto root = std::filesystem::temp_directory_path() / ("bsl-config-queue-" + std::to_string(getpid()));
    std::filesystem::create_directories(root);
    auto destination = root / "config.json";
    const std::string final = R"({"lastSong":"custom_level_ABC","preferredLeaderboard":"BeatLeader","sortAsc":false})";
    {
        ConfigWriteQueue queue([](auto const& path, auto const& contents) {
            assert(BetterSongList::FileUtils::WriteFileAtomic(path, contents));
        });
        for (int i = 0; i < 1000; ++i) queue.Enqueue(destination.string(), std::to_string(i));
        queue.Enqueue(destination.string(), final);
    }
    std::ifstream input(destination);
    std::string actual((std::istreambuf_iterator<char>(input)), {});
    assert(actual == final);
    assert(std::distance(std::filesystem::directory_iterator(root), std::filesystem::directory_iterator{}) == 1);
    std::filesystem::remove_all(root);
    std::cout << "PASS: nonblocking enqueue, bounded coalescing, ordered durable snapshots, shutdown drain, no temporary residue\n";
}
