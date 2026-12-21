// SPDX-License-Identifier: GPL-3.0-or-later

#pragma once

#include <string_view>

namespace tuxblox {

inline bool inheritSessionVariable(std::string_view name) {
    constexpr std::string_view exact[] = {
        "DISPLAY", "XAUTHORITY", "WAYLAND_DISPLAY", "WAYLAND_SOCKET",
        "HOME", "USER", "LOGNAME", "PATH", "SHELL", "TMPDIR", "TMP", "TEMP",
        "LANG", "LANGUAGE", "TZ",
        "XDG_RUNTIME_DIR", "XDG_CONFIG_HOME", "XDG_CONFIG_DIRS", "XDG_CACHE_HOME",
        "XDG_DATA_HOME", "XDG_DATA_DIRS", "XDG_STATE_HOME", "XDG_CURRENT_DESKTOP",
        "XDG_SESSION_TYPE", "DESKTOP_SESSION", "DBUS_SESSION_BUS_ADDRESS",
        "DRI_PRIME", "MESA_LOADER_DRIVER_OVERRIDE", "GBM_BACKEND", "__VK_LAYER_NV_optimus", "__GLX_VENDOR_LIBRARY_NAME",
        "GDK_BACKEND", "GDK_SCALE", "GDK_DPI_SCALE", "GTK_IM_MODULE", "XMODIFIERS",
        "PULSE_SERVER", "PULSE_RUNTIME_PATH", "PIPEWIRE_REMOTE", "ALSA_CONFIG_PATH",
        "SDL_VIDEODRIVER", "SDL_AUDIODRIVER",
    };
    for (const auto key : exact) {
        if (name == key) return true;
    }
    constexpr std::string_view prefixes[] = {
        "LC_", "TUXBLOX_", "WINE", "PROTON_", "DXVK_", "VKD3D_", "VK_",
        "__GL_", "__NV_", "NVIDIA_", "LIBGL_", "MESA_", "XCURSOR_", "FONTCONFIG_",
    };
    for (const auto prefix : prefixes) {
        if (name.compare(0, prefix.size(), prefix) == 0) return true;
    }
    return false;
}

// A proxy URL can carry credentials or name a private host, so only a plain one on this computer passes.
inline bool inheritLocalProxy(std::string_view name, std::string_view value) {
    if (name == "no_proxy" || name == "NO_PROXY") return true;
    if (name != "http_proxy" && name != "https_proxy" &&
        name != "HTTP_PROXY" && name != "HTTPS_PROXY") return false;
    for (const std::string_view host : {"http://127.0.0.1:", "http://localhost:"}) {
        if (value.compare(0, host.size(), host) != 0) continue;
        std::string_view port = value.substr(host.size());
        if (!port.empty() && port.back() == '/') port.remove_suffix(1);
        return !port.empty() && port.size() <= 5 &&
               port.find_first_not_of("0123456789") == std::string_view::npos;
    }
    return false;
}

} // namespace tuxblox
