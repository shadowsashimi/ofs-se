#pragma once

#include "FunscriptAction.h"

#include <cstdint>
#include <string>
#include <vector>

// Copied points on the system clipboard, as text, which is what lets points
// copied in one window of OFS-SE be pasted in another.
namespace OFS_PointClipboard
{

struct Track
{
    // "stroke", "roll" and so on: which track of the other project it goes in.
    std::string axis;
    FunscriptArray actions;
};

struct Points
{
    std::vector<Track> tracks;
    // The track a paste uses when only one can be pasted.
    int32_t lead = 0;
};

std::string ToText(const Points& points) noexcept;
// False for text that is not copied points, or is damaged.
bool FromText(const std::string& text, Points& outPoints) noexcept;

// What is on the clipboard, when it is copied points. Empty otherwise.
std::string Read() noexcept;
void Write(const std::string& text) noexcept;

}
