
#include "player.hpp"

bool save_player(Player player)
{
    String path = "/player_" + String(player.id) + ".json";

    File file = LittleFS.open(path, "w");

    if (!file)
        return false;

    JsonDocument doc;

    doc["player_id"] = player.id;
    doc["score"] = player.score;
    doc["completed"] = true;

    bool success = serializeJson(doc, file) > 0;

    file.close();

    return success;
}
