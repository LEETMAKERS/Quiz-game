
#include "player.hpp"

bool save_player(const Player& player)
{
    JsonDocument doc;

    File file = LittleFS.open("/scores.json", "r");

    if (file)
    {
        DeserializationError error = deserializeJson(doc, file);
        file.close();

        if (error)
            return false;
    }

    if (doc["players"].isNull())
        doc["players"].to<JsonArray>();

    JsonArray records = doc["players"].as<JsonArray>();

    JsonObject record = records.add<JsonObject>();
    record["name"] = player.name;
    record["score"] = player.score;

    file = LittleFS.open("/scores.json", "w");

    if (!file)
        return false;

    bool success = serializeJson(doc, file) > 0;

    file.close();

    return success;
}
