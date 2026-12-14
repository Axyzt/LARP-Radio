#pragma once
#include <windows.h>
#include <string>

// Desktop players captured like Spotify, each with its own output route. Matched by executable name:
// Store and self-updating apps move to a new folder with every version.
struct DesktopPlayer {
    const wchar_t* id;       // [Source] Mode
    const wchar_t* exe;
    const wchar_t* label;
    const wchar_t* section;  // SpotifyRadio.ini section
    const char* station;     // name in the radio wheel
};
inline constexpr DesktopPlayer desktopPlayers[] = {
    {L"applemusic", L"AppleMusic.exe", L"Apple Music", L"AppleMusic", "Apple Music Radio"},
    {L"tidal", L"TIDAL.exe", L"TIDAL", L"TIDAL", "TIDAL Radio"},
    {L"deezer", L"Deezer.exe", L"Deezer", L"Deezer", "Deezer Radio"},
    {L"amazonmusic", L"Amazon Music.exe", L"Amazon Music", L"AmazonMusic", "Amazon Music Radio"},
    {L"qobuz", L"Qobuz.exe", L"Qobuz", L"Qobuz", "Qobuz Radio"},
    {L"cider", L"Cider.exe", L"Cider", L"Cider", "Cider Radio"}
};

struct AudioSource {
    enum class Mode { Spotify, Folder, External, YTMusicDesktop, Disabled, Player };
    Mode mode = Mode::Spotify;
    std::wstring executable;
    const DesktopPlayer* player = nullptr;  // set when mode == Mode::Player

    static AudioSource load(const wchar_t* ini) {
        wchar_t mode[32]{};
        GetPrivateProfileStringW(L"Source", L"Mode", L"app", mode, ARRAYSIZE(mode), ini);
        if (!_wcsicmp(mode, L"app") || !_wcsicmp(mode, L"spotify")) return {};
        if (!_wcsicmp(mode, L"folder")) return {Mode::Folder, {}};
        if (!_wcsicmp(mode, L"ytmdesktop") || !_wcsicmp(mode, L"youtube-music-desktop"))
            return {Mode::YTMusicDesktop, {}};
        if (!_wcsicmp(mode, L"apple-music")) wcscpy_s(mode, L"applemusic");
        for (const auto& player : desktopPlayers)
            if (!_wcsicmp(mode, player.id)) return {Mode::Player, {}, &player};
        if (_wcsicmp(mode, L"external")) return {Mode::Disabled, {}};
        wchar_t path[32768]{};
        const DWORD size = GetPrivateProfileStringW(L"Source", L"ExecutablePath", L"", path, ARRAYSIZE(path), ini);
        if (size < 4 || size >= ARRAYSIZE(path) - 1 || path[1] != L':' || path[2] != L'\\')
            return {Mode::Disabled, {}};
        const auto* separator = wcsrchr(path, L'\\');
        const auto* name = separator ? separator + 1 : path;
        const DWORD attributes = GetFileAttributesW(path);
        if (attributes == INVALID_FILE_ATTRIBUTES || (attributes & FILE_ATTRIBUTE_DIRECTORY)) return {Mode::Disabled, {}};
        for (const auto* allowed : {L"vlc.exe", L"AppleMusic.exe", L"TIDAL.exe", L"Deezer.exe"}) {
            if (!_wcsicmp(name, allowed))
                return {Mode::External, path};
        }
        return {Mode::Disabled, {}};
    }

    bool matches(const wchar_t* image) const {
        if (mode == Mode::External) return !_wcsicmp(image, executable.c_str());
        if (mode == Mode::YTMusicDesktop) {
            const auto* slash = wcsrchr(image, L'\\');
            return slash && !_wcsicmp(slash + 1, L"youtube-music-desktop-app.exe");
        }
        if (mode == Mode::Player) {
            const auto* slash = wcsrchr(image, L'\\');
            return slash && !_wcsicmp(slash + 1, player->exe);
        }
        if (mode != Mode::Spotify) return false;
        const auto* slash = wcsrchr(image, L'\\');
        return slash && !_wcsicmp(slash + 1, L"Spotify.exe");
    }

    const wchar_t* processName() const {
        return mode == Mode::YTMusicDesktop ? L"youtube-music-desktop-app.exe" :
               mode == Mode::Player ? player->exe : L"Spotify.exe";
    }

    bool isDesktopSource() const { return mode == Mode::Spotify || mode == Mode::YTMusicDesktop || mode == Mode::Player ||
                                         mode == Mode::External; }

    // SpotifyRadio.ini section holding this source's output routing.
    const wchar_t* routingSection() const {
        return mode == Mode::YTMusicDesktop ? L"YTMDesktop" : mode == Mode::Player ? player->section : L"AudioRouting";
    }
};
