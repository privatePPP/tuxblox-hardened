# TuxBlox Hardened

> [!IMPORTANT]
> **TuxBlox Hardened is an unofficial fork.** This is not an official TuxBlox release. We are independent of the TuxBlox team and have no affiliation with or endorsement from them.

TuxBlox Hardened runs Roblox Studio on Linux. It builds on [TuxBlox](https://github.com/tuxblox/tuxblox) at [upstream commit 0932fda09](https://github.com/tuxblox/tuxblox/commit/0932fda09840c12b5dd8757c3b5e8a209a88022c).

Privacy is important, but never guaranteed. Check for yourself. This is our best effort.

## Download the prebuilt version

**[Download TuxBlox Hardened for Linux x86-64](https://github.com/privatePPP/tuxblox-hardened/releases/latest)** to skip the hours-long Wine and WebKitGTK build. The release includes the launcher, compatibility layer and Studio MCP gateway. Studio itself comes from Roblox on first install.

Download the `.tar.zst` file and `SHA256SUMS` into the same directory. In a terminal there, run the following as your regular user. The commands stop if verification fails or the destination already exists.

```bash
(
    set -eu
    umask 077
    sha256sum --check SHA256SUMS
    mkdir "$HOME/tuxblox-hardened"
    tar --zstd --no-same-owner -xf tuxblox-hardened-4.0.16.0-hardened.1-linux-x86_64.tar.zst -C "$HOME/tuxblox-hardened" --strip-components=1
    "$HOME/tuxblox-hardened/TuxBloxLauncher"
)
```

Keep the folder writable. The first run creates its own Wine environment. Use **Install Studio** in the launcher and sign in through Roblox. The package starts in staging mode so you can test it alongside an existing installation. Close the launcher before removing `$HOME/tuxblox-hardened/.tuxblox-staging` if you want desktop integration.

The upstream installer downloads the upstream version. For fork updates, check [this fork’s releases](https://github.com/privatePPP/tuxblox-hardened/releases).

## What changed

- Removed the launcher’s crash report uploads, connectivity probes, Discord Rich Presence, and server-region lookups.
- Replaced remote feature flag downloads with compiled defaults and local configuration.
- Removed launcher self-updates and remote version-history lookups. Official Roblox updates still use Roblox’s services.
- Restricted the environment inherited by Wine sessions and tightened permissions on new settings and log files.

## Privacy

The fork keeps the official Roblox client and its signature checks. Studio, plugins, and connected MCP clients can still use the network and access local data. Raw logs may contain sensitive information. Use the [local diagnostics tool](tools/private/diagnostics.py) to extract application names and exit codes.

### Privacy disclosures in upstream TuxBlox

The August 8, 2026 [TuxBlox privacy policy](https://tuxblox.net/privacy) indicates that only crash reporting contacts TuxBlox servers. The upstream [FAQ](https://tuxblox.net/docs/getting-started/faq) also describes a startup update check. The launcher can request [configuration settings](https://github.com/tuxblox/tuxblox/blob/0932fda09840c12b5dd8757c3b5e8a209a88022c/shared/flags/FlagManager.cpp#L318) from TuxBlox and, when [server-region lookup](https://github.com/tuxblox/tuxblox/blob/0932fda09840c12b5dd8757c3b5e8a209a88022c/launcher/src/server_region.cpp#L93-L98) is enabled, send TuxBlox the Roblox game server’s IP address.

The policy’s list of crash report fields also appears incomplete. Reports can include [launcher-configured environment variables and Roblox FastFlags](https://github.com/tuxblox/tuxblox/blob/0932fda09840c12b5dd8757c3b5e8a209a88022c/launcher/src/crash_report.cpp#L189-L193), alongside [log excerpts](https://github.com/tuxblox/tuxblox/blob/0932fda09840c12b5dd8757c3b5e8a209a88022c/launcher/src/crash_report.cpp#L214-L229) that may contain a Roblox account ID or place name.

These are my personal observations about the versions I read. I’m not offering a legal opinion or conducting a legal review of the privacy policy.

## Build from source

To build this fork in its own directory, use a normal user account with Git, Make, Podman, Python 3 and the [upstream build prerequisites](https://tuxblox.net/docs/development/building-from-source). The first build downloads dependencies and can take several hours.

```bash
git clone --branch hardened https://github.com/privatePPP/tuxblox-hardened.git
cd tuxblox-hardened
./tools/private/build.sh
./tools/private/stage.sh "$HOME/tuxblox-hardened-stage"
```

The staging script requires a new directory. It keeps desktop integration disabled while you test the build. The Studio MCP gateway is the staged directory’s `studio-mcp` executable. Start Studio in the same installation first.

## Upstream changes

GitHub compares the fork’s default branch, `hardened`, with upstream’s `main`. **Ahead** counts commits unique to this fork. **Behind** counts upstream commits that have yet to be merged. The upstream changes include Studio window and session fixes alongside Discord and server-region features that this fork deliberately removes. We review those changes separately before bringing them into a build.

Report fork-specific issues to the fork maintainer. Keep session logs, authentication data, and private projects out of public reports.

## Legal & Disclaimer

- **TuxBlox is an independent, unofficial community project.** It is not affiliated with, authorized or endorsed by Roblox Corporation. Roblox is a trademark of Roblox Corporation.
- **TuxBlox's own code is licensed under GPL-3.0-or-later.**
- **This project includes a modified version of WineHQ's [Wine](https://gitlab.winehq.org/wine/wine) and parts of Valve's [Proton](https://github.com/ValveSoftware/Proton)**, which remain licensed under LGPL-2.1-or-later. TuxBlox's own code inside `compat/` (`compat/tuxblox/` and `compat/webkitgtk/bundle/`) is GPL-3.0-or-later.
- See [`third_party_licenses/`](third_party_licenses/) for the full licence text of all third-party code in this repository.
