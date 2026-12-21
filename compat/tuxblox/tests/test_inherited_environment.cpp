// SPDX-License-Identifier: GPL-3.0-or-later

#include "launch/inherited_environment.h"

#include <cassert>

int main() {
    using tuxblox::inheritSessionVariable;
    assert(inheritSessionVariable("WAYLAND_DISPLAY"));
    assert(inheritSessionVariable("XAUTHORITY"));
    assert(inheritSessionVariable("DBUS_SESSION_BUS_ADDRESS"));
    assert(inheritSessionVariable("__NV_PRIME_RENDER_OFFLOAD"));
    assert(inheritSessionVariable("__VK_LAYER_NV_optimus"));
    assert(inheritSessionVariable("__GLX_VENDOR_LIBRARY_NAME"));
    assert(inheritSessionVariable("DXVK_HUD"));
    assert(inheritSessionVariable("TUXBLOX_WEBVIEW_GPU"));
    assert(!inheritSessionVariable("OPENAI_API_KEY"));
    assert(!inheritSessionVariable("GH_TOKEN"));
    assert(!inheritSessionVariable("GIT_ASKPASS"));
    assert(!inheritSessionVariable("AWS_SECRET_ACCESS_KEY"));
    assert(!inheritSessionVariable("SSH_AUTH_SOCK"));
    assert(!inheritSessionVariable("SSLKEYLOGFILE"));
    assert(!inheritSessionVariable("HTTP_PROXY"));
    using tuxblox::inheritLocalProxy;
    assert(inheritLocalProxy("https_proxy", "http://127.0.0.1:8880"));
    assert(inheritLocalProxy("HTTP_PROXY", "http://localhost:8880/"));
    assert(inheritLocalProxy("no_proxy", "localhost,127.0.0.1"));
    assert(!inheritLocalProxy("https_proxy", "http://name:secret@127.0.0.1:8880"));
    assert(!inheritLocalProxy("https_proxy", "http://127.0.0.1:8880@proxy.example:80"));
    assert(!inheritLocalProxy("https_proxy", "http://proxy.example:80"));
    assert(!inheritLocalProxy("https_proxy", "http://127.0.0.1:"));
    assert(!inheritLocalProxy("GH_TOKEN", "http://127.0.0.1:8880"));
}
