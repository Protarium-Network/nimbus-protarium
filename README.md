# Nimbus Protarium
## Protarium account manager for the 3DS

Nimbus Protarium connects your 3DS to the Protarium network, which brings online features back to 3DS games (Pokémon X/Y/OR/AS, Puyo Puyo Tetris and more).
It is a fork of [Pretendo's Nimbus](https://github.com/PretendoNetwork/nimbus) with a third network, **Protarium**, next to Nintendo and Pretendo, and
[Protarium Connect](#protarium-connect) built in. Join us on [Discord](https://discord.gg/SgpQakv25t).

## Usage

1. Grab the latest `Nimbus-Protarium` zip from the [Releases](https://github.com/Protarium-Network/nimbus-protarium/releases) page
2. Extract it to the root of your 3DS SD card
3. Install Nimbus Protarium using FBI (or FBI Reloaded) if using the CIA build
4. Run Nimbus Protarium and select Protarium, Pretendo or Nintendo
     - If it doesn't work, reboot your 3DS while holding SELECT and ensure that "Enable loading external FIRMs and modules" and "Enable game patching" are both turned on, as well as ensuring that your Luma3DS version is up to date
5. Enable the Nimbus plugin by entering into the Rosalina menu and setting the "Plugin Loader" to "Enabled"

## Networks

- Bottom screen shows three cards (Nintendo / Pretendo / Protarium). Select with touch, D-pad/Circle Pad + A.
- Pretendo and Protarium share the Pretendo friend account (slot 2) and the "test" NASC environment. They differ only by the Luma patches installed from `3ds/nimbus/variants/<network>/` (see `variants/README.md`). The installed network is remembered in `/3ds/nimbus/active-network.txt`.
- Switching Pretendo <-> Protarium only reinstalls patches (then reboots). Switching to/from Nintendo also swaps the friend account.
- Azahar: the URL replacement rules are registered per network.

## Protarium Connect

After selecting Pretendo or Protarium and rebooting, open the Friends List once and press B on the main screen. This registers your Friends account on the Protarium servers.

## Building

1. Clone the repository recursively using `git clone https://github.com/Protarium-Network/nimbus-protarium --recursive`
    - If you have cloned the repository previously, please run `git pull` and `make clean` while in the nimbus-protarium folder to avoid errors and broken files
    - On top of that, if you cloned it before 1.0.2 released, you might also need to run `git submodule update --init --recursive` while in the nimbus-protarium folder
2. Install devkitARM, libctru 2.5.0 or later, `3ds-curl`, `3ds-mbedtls`, `3ds-zlib`, [CTRPluginFramework](https://gitlab.com/thepixellizeross/ctrpluginframework), [3gxtool](https://gitlab.com/thepixellizeross/3gxtool), [armips](https://github.com/Kingcom/armips), [makerom](https://github.com/3DSGuy/Project_CTR), [bannertool](https://github.com/Steveice10/bannertool) and [flips](https://github.com/Alcaro/Flips)
3. Copy [decompressed `code.bin`](DECOMPRESSING.md) files from the act, friends, http, miiverse, socket and ssl sysmodules in their respective `patches` directories (any Miiverse code.bin works for the miiverse module)
4. Run `make`

## Credits

Thanks to:

- [pinklimes](https://github.com/gitlimes) for the CIA version banner
- [TraceEntertains](https://github.com/TraceEntertains) for making a CIA version of Nimbus and maintaining the project
- [DaniElectra](https://github.com/DaniElectra) for making the 3DS HTTP and Socket patches and maintaining the project
- [SciresM](https://github.com/SciresM) for making the 3DS SSL patches
- [zaksabeast](https://github.com/zaksabeast) for the original 3ds-Friend-Account-Manager and all the research into the friends and act system titles
- [shutterbug2000](https://github.com/shutterbug2000) for the GUI
- [libctru](https://github.com/devkitPro/libctru) for the `frda.c` base, homebrew template, and other library functions (and thanks to citro2d for part of a system font function)
- [Universal-Core](https://github.com/Universal-Team/Universal-Core) for the string drawing functions
- [Fangal-Airbag](https://github.com/Fangal-Airbag) for making the account switcher GUI support button controls
- All other 3DS researchers

## Credits

Thanks to:

- [pinklimes](https://github.com/gitlimes) for the CIA version banner
- [TraceEntertains](https://github.com/TraceEntertains) for making a CIA version of Nimbus and maintaining the project
- [DaniElectra](https://github.com/DaniElectra) for making the 3DS HTTP and Socket patches and maintaining the project
- [SciresM](https://github.com/SciresM) for making the 3DS SSL patches
- [zaksabeast](https://github.com/zaksabeast) for the original 3ds-Friend-Account-Manager and all the research into the friends and act system titles
- [shutterbug2000](https://github.com/shutterbug2000) for the GUI
- [libctru](https://github.com/devkitPro/libctru) for the `frda.c` base, homebrew template, and other library functions (and thanks to citro2d for part of a system font function)
- [Universal-Core](https://github.com/Universal-Team/Universal-Core) for the string drawing functions
- [Fangal-Airbag](https://github.com/Fangal-Airbag) for making the account switcher GUI support button controls
- All other 3DS researchers

## About this fork

Based on upstream Nimbus 2.2.0. The source of the first Protarium release was lost, so this tree was rewritten from the behaviour of that build. It builds with the image in `docker/` and has been run on a console.
