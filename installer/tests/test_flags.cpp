// TuxBlox - Linux Compatibility Layer for the Roblox Engine
// Copyright (C) 2026 TuxBlox Developers
//
// This program is free software: you can redistribute it and/or modify
// it under the terms of the GNU General Public License as published by
// the Free Software Foundation, either version 3 of the License, or
// (at your option) any later version.
//
// This program is distributed in the hope that it will be useful,
// but WITHOUT ANY WARRANTY; without even the implied warranty of
// MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
// GNU General Public License for more details.
//
// You should have received a copy of the GNU General Public License
// along with this program. If not, see <https://www.gnu.org/licenses/>.

#include "flag_startup.h"
#include <cassert>
#include <cstdlib>
#include <filesystem>
#include <fstream>

int main() {
    using namespace tuxblox;
    char pattern[] = "/tmp/tuxblox-flags-XXXXXX";
    const char* directory = mkdtemp(pattern);
    assert(directory);
    const std::filesystem::path flags = std::filesystem::path(directory) / "flags.json";
    std::ofstream(flags) << R"({"tuxbloxTestLocal":true})";
    initInstallerFlags(directory);
    assert(flagBool("tuxbloxTestLocal"));
    std::ofstream(flags) << R"({"tuxbloxTestLocal":false})";
    assert(flagBool("tuxbloxTestLocal"));
    resetFlags();
    initInstallerFlags(directory);
    assert(!flagBool("tuxbloxTestLocal"));
    std::filesystem::remove(flags);
    std::filesystem::remove(directory);
}
