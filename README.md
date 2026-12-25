# TuxBlox Hardened

An independent, privacy-focused fork of [TuxBlox](https://github.com/tuxblox/tuxblox) for running Roblox Studio on Linux. This fork is based on [upstream commit 0932fda09](https://github.com/tuxblox/tuxblox/commit/0932fda09840c12b5dd8757c3b5e8a209a88022c).

## What changed

- Removed the launcher’s crash report uploads, connectivity probes, Discord Rich Presence, and server-region lookups.
- Replaced remote feature flag downloads with compiled defaults and local configuration.
- Removed launcher self-updates and remote version-history lookups. Official Roblox updates still use Roblox’s services.
- Restricted the environment inherited by Wine sessions and tightened permissions on new settings and log files.

The fork keeps the official Roblox client and its signature checks. Studio, plugins, and connected MCP clients can still use the network and access local data. Raw logs may contain sensitive information. Use the [local diagnostics tool](tools/private/diagnostics.py) to extract application names and exit codes.

## Build and stage

The upstream installer downloads upstream binaries. To try this fork in its own directory, use a normal user account with Git, Make, Podman, Python 3 and the [upstream build prerequisites](https://tuxblox.net/docs/development/building-from-source). The first build downloads dependencies and can take several hours.

```bash
git clone https://github.com/privatePPP/tuxblox-hardened.git
cd tuxblox-hardened
./tools/private/build.sh
./tools/private/stage.sh "$HOME/tuxblox-hardened-stage"
```

The staging script requires a new directory. It keeps desktop integration disabled while you test the build. The Studio MCP gateway is the staged directory’s `studio-mcp` executable. Start Studio in the same installation first.

Report fork-specific issues to the fork maintainer. Keep session logs, authentication data, and private projects out of public reports.

## Legal & Disclaimer

- **TuxBlox is an independent, unofficial community project.** It is not affiliated with, authorized or endorsed by Roblox Corporation. Roblox is a trademark of Roblox Corporation.
- **TuxBlox's own code is licensed under GPL-3.0-or-later.**
- **This project includes a modified version of WineHQ's [Wine](https://gitlab.winehq.org/wine/wine) and parts of Valve's [Proton](https://github.com/ValveSoftware/Proton)**, which remain licensed under LGPL-2.1-or-later. TuxBlox's own code inside `compat/` (`compat/tuxblox/` and `compat/webkitgtk/bundle/`) is GPL-3.0-or-later.
- See [`third_party_licenses/`](third_party_licenses/) for the full licence text of all third-party code in this repository.
