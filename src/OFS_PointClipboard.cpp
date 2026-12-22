#include "OFS_PointClipboard.h"

#include "OFS_UiDriver.h"
#include "OFS_Util.h"

#include "SDL.h"

#include <cmath>

namespace OFS_PointClipboard
{

// How the text starts, so other text is told apart without parsing it. Keys
// are written in alphabetical order, which puts this one first.
static constexpr const char* Marker = "{\"ofs-se-points\":1,";

// A scripted run keeps to a clipboard of its own, a file in its throwaway
// profile, so tests neither overwrite what the user has copied nor read each
// other's. OFS_UITEST_CLIPBOARD=1 uses the real one.
static bool usesFile() noexcept
{
    static const bool file = OFS_UiDriver::Enabled() && SDL_getenv("OFS_UITEST_CLIPBOARD") == nullptr;
    return file;
}

std::string ToText(const Points& points) noexcept
{
    auto tracks = nlohmann::json::array();
    for (auto& track : points.tracks) {
        auto list = nlohmann::json::array();
        for (auto& action : track.actions) {
            // Milliseconds, to a tenth, which is finer than any point is placed.
            list.push_back({ std::round((double)action.atS * 10000.0) / 10.0, action.pos });
        }
        tracks.push_back({ { "axis", track.axis }, { "points", std::move(list) } });
    }
    nlohmann::json root = {
        { "ofs-se-points", 1 },
        { "primary", points.lead },
        { "tracks", std::move(tracks) },
    };
    return root.dump(-1, ' ', false, nlohmann::json::error_handler_t::replace);
}

bool FromText(const std::string& text, Points& outPoints) noexcept
{
    if (text.rfind(Marker, 0) != 0) return false;
    const auto root = nlohmann::json::parse(text, nullptr, false);
    if (!root.is_object() || !root.contains("tracks") || !root["tracks"].is_array()) return false;

    Points points;
    for (auto& item : root["tracks"]) {
        if (!item.is_object() || !item.contains("points") || !item["points"].is_array()) return false;
        Track track;
        if (item.contains("axis") && item["axis"].is_string()) track.axis = item["axis"].get<std::string>();
        for (auto& point : item["points"]) {
            if (!point.is_array() || point.size() != 2 || !point[0].is_number() || !point[1].is_number()) return false;
            const double at = point[0].get<double>() / 1000.0;
            const double pos = point[1].get<double>();
            if (!(at >= 0.0 && at < 1e6) || !(pos >= 0.0 && pos <= 100.0)) return false;
            track.actions.emplace(FunscriptAction((float)at, (int32_t)pos));
        }
        if (track.actions.empty()) return false;
        points.tracks.push_back(std::move(track));
    }
    if (points.tracks.empty()) return false;
    if (root.contains("primary") && root["primary"].is_number_integer()) {
        points.lead = Util::Clamp(root["primary"].get<int32_t>(), 0, (int32_t)points.tracks.size() - 1);
    }
    outPoints = std::move(points);
    return true;
}

std::string Read() noexcept
{
    std::string text;
    if (usesFile()) {
        text = Util::ReadFileString(Util::Prefpath("clipboard.txt").c_str());
    }
    else if (SDL_HasClipboardText()) {
        if (char* copied = SDL_GetClipboardText()) {
            text = copied;
            SDL_free(copied);
        }
    }
    if (text.rfind(Marker, 0) != 0) text.clear();
    return text;
}

void Write(const std::string& text) noexcept
{
    if (usesFile()) {
        Util::WriteFile(Util::Prefpath("clipboard.txt").c_str(), text.data(), text.size());
    }
    else if (SDL_SetClipboardText(text.c_str()) != 0) {
        LOGF_WARN("Could not put the copied points on the clipboard: %s", SDL_GetError());
    }
}

}
