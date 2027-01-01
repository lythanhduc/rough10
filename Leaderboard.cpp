// Leaderboard client implementation. See Leaderboard.h for usage.

#include "include/Leaderboard.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>

#include "raylib.h"

#ifdef __EMSCRIPTEN__
#include <emscripten.h>
#endif

namespace {

std::vector<LeaderboardEntry> g_entries;
bool g_loaded = false;
std::string g_playerName;

// Very small JSON reader for the exact shape our server returns:
// [{"rank":1,"name":"Fray","score":120,"createdAt":...}, ...]
std::vector<LeaderboardEntry> ParseEntries(const char* json) {
    std::vector<LeaderboardEntry> result;
    const char* p = json;
    while ((p = std::strstr(p, "\"name\"")) != nullptr) {
        LeaderboardEntry entry;
        const char* colon = std::strchr(p, ':');
        if (!colon) break;
        const char* quoteStart = std::strchr(colon, '"');
        if (!quoteStart) break;
        const char* quoteEnd = std::strchr(quoteStart + 1, '"');
        if (!quoteEnd) break;
        entry.name.assign(quoteStart + 1, quoteEnd);

        const char* scoreKey = std::strstr(quoteEnd, "\"score\"");
        if (!scoreKey) break;
        const char* scoreColon = std::strchr(scoreKey, ':');
        if (!scoreColon) break;
        entry.score = std::atoi(scoreColon + 1);
        entry.rank = static_cast<int>(result.size()) + 1;
        result.push_back(entry);
        p = quoteEnd + 1;
    }
    return result;
}

}  // namespace

#ifdef __EMSCRIPTEN__
// Called from JavaScript when the GET /leaderboard response arrives.
extern "C" EMSCRIPTEN_KEEPALIVE void Leaderboard_OnData(const char* json) {
    g_entries = ParseEntries(json);
    g_loaded = true;
}
#endif

namespace Leaderboard {

void UpdateNameInput() {
    int key = GetCharPressed();
    while (key > 0) {
        if (key >= 32 && key <= 126 && g_playerName.size() < 12) {
            g_playerName.push_back(static_cast<char>(key));
        }
        key = GetCharPressed();
    }

    if (IsKeyPressed(KEY_BACKSPACE) && !g_playerName.empty()) {
        g_playerName.pop_back();
    }
}

std::string PlayerName() {
    return g_playerName.empty() ? "Player" : g_playerName;
}

void ClearNameInput() {
    g_playerName.clear();
}

void DrawNameInput(int x, int y) {
    const int width = 400;
    const int height = 48;

    DrawText("ENTER YOUR NAME", x, y - 34, 24, GOLD);
    DrawRectangle(x, y, width, height, Fade(BLACK, 0.75f));
    DrawRectangleLines(x, y, width, height, GOLD);

    const bool showCursor = static_cast<int>(GetTime() * 2) % 2 == 0;
    const std::string text = g_playerName + (showCursor ? "_" : "");
    DrawText(text.c_str(), x + 16, y + 12, 26, RAYWHITE);
}

void SubmitScore(const std::string& playerName, int score) {
#ifdef __EMSCRIPTEN__
    EM_ASM({
        const name = UTF8ToString($0);
        const score = $1;
        const url = UTF8ToString($2) + "/leaderboard";
        fetch(url, {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify({ name: name, score: score })
        }).then(r => r.json())
          .then(d => {
              console.log("Leaderboard submit:", d);
              // Refresh rankings after the score is saved, so the new
              // entry shows up in the panel right away.
              return fetch(url + "?limit=10");
          })
          .then(r => r.text())
          .then(text => {
              const len = lengthBytesUTF8(text) + 1;
              const ptr = _malloc(len);
              stringToUTF8(text, ptr, len);
              ccall("Leaderboard_OnData", null, ["number"], [ptr]);
              _free(ptr);
          })
          .catch(e => console.error("Leaderboard submit failed:", e));
    }, playerName.c_str(), score, ServerUrl());
#else
    std::printf("[leaderboard] (desktop) would submit %s = %d to %s/leaderboard\n",
                playerName.c_str(), score, ServerUrl());
#endif
}

void FetchTop10() {
#ifdef __EMSCRIPTEN__
    EM_ASM({
        const url = UTF8ToString($0) + "/leaderboard?limit=10";
        fetch(url)
            .then(r => r.text())
            .then(text => {
                const len = lengthBytesUTF8(text) + 1;
                const ptr = _malloc(len);
                stringToUTF8(text, ptr, len);
                ccall("Leaderboard_OnData", null, ["number"], [ptr]);
                _free(ptr);
            })
            .catch(e => console.error("Leaderboard fetch failed:", e));
    }, ServerUrl());
#else
    std::printf("[leaderboard] (desktop) would fetch %s/leaderboard?limit=10\n",
                ServerUrl());
#endif
}

bool IsLoaded() { return g_loaded; }

const std::vector<LeaderboardEntry>& Entries() { return g_entries; }

void Draw(int x, int y) {
    const int width = 400;
    const int rowHeight = 32;
    const int headerHeight = 48;
    const int rows = g_loaded ? static_cast<int>(g_entries.size()) : 1;
    const int height = headerHeight + rows * rowHeight + 16;

    DrawRectangle(x, y, width, height, Fade(BLACK, 0.75f));
    DrawRectangleLines(x, y, width, height, GOLD);
    DrawText("LEADERBOARD", x + 20, y + 12, 28, GOLD);

    if (!g_loaded) {
        DrawText("Loading...", x + 20, y + headerHeight + 4, 20, RAYWHITE);
        return;
    }
    if (g_entries.empty()) {
        DrawText("No scores yet", x + 20, y + headerHeight + 4, 20, RAYWHITE);
        return;
    }

    for (size_t i = 0; i < g_entries.size(); ++i) {
        const auto& e = g_entries[i];
        const int rowY = y + headerHeight + static_cast<int>(i) * rowHeight;
        Color color = (i == 0) ? GOLD : RAYWHITE;
        DrawText(TextFormat("%d.", e.rank), x + 20, rowY, 22, color);
        DrawText(e.name.c_str(), x + 70, rowY, 22, color);
        const char* scoreText = TextFormat("%d", e.score);
        DrawText(scoreText, x + width - 20 - MeasureText(scoreText, 22), rowY, 22, color);
    }
}

}  // namespace Leaderboard
