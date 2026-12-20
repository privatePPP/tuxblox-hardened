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
#include "FlagManager.h"
#include "release_stamp.h"
#include "packaged_form.h"
#include "version.h"
#include <algorithm>
#include <cstdlib>
#include <cstdint>
#include "roblox_config.h"
#include "user_agent.h"
#include <filesystem>
#include <system_error>

namespace tuxblox {

namespace {

// What the Roblox installer ran with before the number was a flag, and a ceiling that is
// about saturating a connection rather than a machine: past this it is more sockets, not
// more speed, and Roblox's CDN sees a burst it has no reason to welcome.
constexpr int kDefaultInstallerWorkers = 4;
constexpr int kMaxInstallerWorkers = 16;

} // namespace

const LauncherFlags& launcherFlags() {
    // Sealed on the first call, which initLauncherFlags() makes deliberately so the wait
    // happens there and not under a window that is trying to draw.
    static const LauncherFlags flags = [] {
        LauncherFlags out;
        out.robloxNextVersion = flagBool("tuxbloxEnableRobloxNextVersionDownload");
        out.updater = !flagBool("tuxbloxDisableUpdater");
        out.followPromotedBuild =
            flagBool("tuxbloxEnableChannelToUpperChannelUpgradeOnBuildPromotion");
        out.translateWindowsShortcuts = flagBool("tuxbloxTranslateWindowsShortcuts");
        if (flagBool("tuxbloxEnableParallelWorkersForRobloxInstaller")) {
            const int64_t asked = flagInt("tuxbloxRobloxInstallerParallelWorkers");
            // Clamped rather than trusted: this is a thread count, and a set of flags that
            // predates the number would otherwise read as 0 and download nothing at all.
            out.robloxInstallerWorkers =
                asked <= 0 ? kDefaultInstallerWorkers
                           : static_cast<int>(std::min<int64_t>(asked, kMaxInstallerWorkers));
        }
        out.privacyPolicyVersion = flagString("tuxbloxPrivacyPolicyVersion");
        out.termsOfUseVersion = flagString("tuxbloxTermsOfUseVersion");
        return out;
    }();
    return flags;
}

void initLauncherFlags(const std::string& installDir) {
    initFlags(installDir);
}

} // namespace tuxblox
