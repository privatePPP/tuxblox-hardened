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

#include "settings.h"
#include "i18n.h"
#include "json.hpp"
#include "system_info.h"
#include "system_requirements.h"
#include <cstdio>
#include <cstdlib>
#include <fcntl.h>
#include <filesystem>
#include <unistd.h>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace tuxblox {

namespace {

std::string settingsFilePath(const std::string& installDir) {
    return installDir + "/settings.json";
}

bool isKnownTheme(const std::string& theme) {
    return theme == "system" || theme == "grey" || theme == "light";
}

// the two that went were both dark, so they land on the one that stayed
std::string migrateTheme(const std::string& theme) {
    if (theme == "dark" || theme == "christmas") return "grey";
    return theme;
}

bool isKnownDirectxRuntime(const std::string& runtime) {
    return runtime == "dxvk" || runtime == "wined3d";
}

bool isKnownChannel(const std::string& channel) {
    return channel == "stable" || channel == "canary" || channel == "experimental";
}

std::string migrateChannel(const std::string& channel) {
    return channel == "dev" ? "experimental" : channel;
}

std::string mergeLegacyEnvVars(const nlohmann::json& j) {
    std::string proton = j.value("proton_env_vars", std::string());
    std::string global = j.value("global_env_vars", std::string());
    if (proton.empty()) return global;
    if (global.empty()) return proton;
    return proton + " " + global;
}

std::vector<FastFlag> fastFlagsFromJson(const nlohmann::json& j) {
    std::vector<FastFlag> flags;
    if (!j.is_array()) return flags;
    for (const auto& entry : j) {
        if (!entry.is_object()) continue;
        FastFlag flag;
        flag.name = entry.value("name", std::string());
        flag.value = entry.value("value", std::string());
        if (flag.name.empty()) continue;
        flags.push_back(std::move(flag));
    }
    return flags;
}

std::vector<FastFlag> fastFlagsForTarget(const nlohmann::json& parent, const char* key) {
    if (!parent.is_object()) return {};
    const auto it = parent.find(key);
    if (it == parent.end()) return {};
    return fastFlagsFromJson(*it);
}

nlohmann::json fastFlagsToJson(const std::vector<FastFlag>& flags) {
    nlohmann::json array = nlohmann::json::array();
    for (const auto& flag : flags) {
        if (flag.name.empty()) continue;
        array.push_back({{"name", flag.name}, {"value", flag.value}});
    }
    return array;
}

} // namespace

Settings loadSettings(const std::string& installDir) {
    Settings settings;
    try {
        std::ifstream file(settingsFilePath(installDir));
        if (!file) return settings;

        nlohmann::json j;
        file >> j;

        settings.envVars = j.contains("env_vars") ? j.at("env_vars").get<std::string>()
                                                   : mergeLegacyEnvVars(j);
        std::string channel = migrateChannel(j.value("channel", std::string("stable")));
        settings.channel = isKnownChannel(channel) ? channel : "stable";
        // read leniently, same reasoning as "channel" above.
        settings.autoUpdate = j.value("auto_update", false);
        settings.webviewGpu = j.value("webview_gpu", true);
        settings.noRollback = j.value("norollback", false);
        settings.virtualDesktop = j.value("virtual_desktop", false);
        settings.wineFileDialog = j.value("wine_file_dialog", false);
        settings.debugLogging = j.value("debug_logging", false);
        settings.vsync = j.value("vsync", true);
        settings.parallelShaderCompile = j.value("parallel_shader_compile", true);
        settings.minimizeToBackground = j.value("minimize_to_background", false);
        settings.setDefaultHandler = j.value("set_default_handler", true);
        settings.gpu = j.value("gpu", std::string(""));
        const std::string directx = j.value("directx_runtime", std::string("dxvk"));
        settings.directxRuntime = isKnownDirectxRuntime(directx) ? directx : "dxvk";
        const std::string theme = migrateTheme(j.value("theme", std::string("system")));
        settings.theme = isKnownTheme(theme) ? theme : "system";
        settings.language = i18n::normalizeLanguageSetting(
            j.value("language", std::string("system")));
        const auto welcome = j.find("welcome_seen");
        settings.welcomeSeen = welcome != j.end() && welcome->is_boolean() && welcome->get<bool>();
        const auto last = j.find("last_version");
        settings.lastVersion = last != j.end() && last->is_string() ? last->get<std::string>() : std::string();

        const auto fastFlags = j.find("fast_flags");
        if (fastFlags != j.end()) {
            settings.fastFlags.player = fastFlagsForTarget(*fastFlags, "player");
            settings.fastFlags.studio = fastFlagsForTarget(*fastFlags, "studio");
        }
        return settings;
    } catch (...) {
        return Settings{};
    }
}

void saveSettings(const std::string& installDir, const Settings& settings) {
    try {
        std::error_code ec;
        fs::create_directories(installDir, ec);

        nlohmann::json j;
        j["env_vars"] = settings.envVars;
        j["channel"] = settings.channel;
        j["auto_update"] = settings.autoUpdate;
        j["webview_gpu"] = settings.webviewGpu;
        j["norollback"] = settings.noRollback;
        j["virtual_desktop"] = settings.virtualDesktop;
        j["wine_file_dialog"] = settings.wineFileDialog;
        j["debug_logging"] = settings.debugLogging;
        j["vsync"] = settings.vsync;
        j["parallel_shader_compile"] = settings.parallelShaderCompile;
        j["minimize_to_background"] = settings.minimizeToBackground;
        j["set_default_handler"] = settings.setDefaultHandler;
        j["gpu"] = settings.gpu;
        j["directx_runtime"] = settings.directxRuntime;
        j["theme"] = settings.theme;
        j["language"] = settings.language;
        j["welcome_seen"] = settings.welcomeSeen;
        j["last_version"] = settings.lastVersion;
        j["fast_flags"] = {{"player", fastFlagsToJson(settings.fastFlags.player)},
                            {"studio", fastFlagsToJson(settings.fastFlags.studio)}};

        const std::string contents = j.dump(2);
        const std::string destination = settingsFilePath(installDir);
        std::string temporary = destination + ".tmp.XXXXXX";
        const int fd = mkostemp(temporary.data(), O_CLOEXEC);
        if (fd < 0) return;
        FILE* file = fdopen(fd, "wb");
        if (!file) {
            close(fd);
            unlink(temporary.c_str());
            return;
        }
        const bool wrote = fwrite(contents.data(), 1, contents.size(), file) == contents.size();
        const bool closed = fclose(file) == 0;
        if (!wrote || !closed || rename(temporary.c_str(), destination.c_str()) != 0) {
            unlink(temporary.c_str());
        }
    } catch (...) {
    }
}

std::vector<std::string> parseEnvPairs(const std::string& text) {
    std::vector<std::string> pairs;
    std::istringstream stream(text);
    std::string token;
    while (stream >> token) {
        if (token.find('=') != std::string::npos) {
            pairs.push_back(token);
        }
    }
    return pairs;
}

std::string joinEnvPairs(const std::vector<std::string>& pairs) {
    std::string text;
    for (const std::string& pair : pairs) {
        if (pair.empty()) continue;
        if (!text.empty()) text += " ";
        text += pair;
    }
    return text;
}

bool runsWineD3D(const Settings& settings) {
    if (settings.directxRuntime == "wined3d") return true;
    // DXVK needs a Vulkan 1.3 device
    return !vulkanRunsDxvk() && !bypassesSystemRequirements();
}

std::vector<std::string> launchEnvPairs(const Settings& settings) {
    std::vector<std::string> pairs;
    if (!settings.gpu.empty()) {
        pairs = gpuEnvForSelection(settings.gpu, enumerateGpus("/sys/class/drm"));
    }

    pairs.push_back(settings.webviewGpu ? "TUXBLOX_WEBVIEW_GPU=1" : "TUXBLOX_WEBVIEW_GPU=0");

    if (settings.virtualDesktop) {
        pairs.push_back("TUXBLOX_VIRTUAL_DESKTOP=1");
    }

    if (settings.wineFileDialog) {
        pairs.push_back("TUXBLOX_USE_WINE_FILE_DIALOG=1");
    }

    if (settings.debugLogging) {
        pairs.push_back("TUXBLOX_DEBUG=1");
    }

    if (runsWineD3D(settings)) {
        pairs.push_back("TUXBLOX_USE_WINED3D=1");
    }

    for (auto& pair : exportedEnvPairs(settings)) {
        pairs.push_back(std::move(pair));
    }
    return pairs;
}

std::vector<std::string> exportedEnvPairs(const Settings& settings) {
    // Only graphics preferences may cross from settings into a child process.
    std::vector<std::string> allowed;
    for (const auto& pair : parseEnvPairs(settings.envVars)) {
        const auto name = pair.substr(0, pair.find('='));
        if (name == "DXVK_HUD" || name == "DXVK_FRAME_RATE" || name == "DRI_PRIME" ||
            name == "vblank_mode" || name == "MESA_VK_WSI_PRESENT_MODE") {
            allowed.push_back(pair);
        }
    }
    return allowed;
}

} // namespace tuxblox
