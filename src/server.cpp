
#include "server.hpp"

bool check_name(std::string &name, std::vector<Player> &players)
{
    for (auto &player: players)
    {
        Serial.print(name.c_str());
        Serial.print(" ");
        Serial.print(player.name.c_str());
        Serial.print(" ");

        if (player.name == name)
        {
            Serial.println("Equal");
            return false;
        }
    }

    Serial.println(name.c_str());
    return true;
}

bool post_name(std::string &name, std::vector<Player> &players, int player_id)
{
    if (check_name(name, players))
    {
        Player player_session;

        player_session.name = name;
        player_session.id = player_id;

        players.push_back(player_session);

        return true;
    }
    return false;
}

void serveFile(const char* path, const char* contentType, WebServer &server)
{
	File file = LittleFS.open(path, "r");

	if (!file) 
	{
		server.send(404, "text/plain", "File not found");
		return;
	}

	server.streamFile(file, contentType);
	file.close();
}

JsonDocument get_players_scores()
{
    JsonDocument doc;

    File file = LittleFS.open("/scores.json", "r");

    if (!file)
    {
        Serial.println("Failed to open scores.json");
        return doc;
    }

    DeserializationError error = deserializeJson(doc, file);
    file.close();

    if (error)
    {
        Serial.println("Failed to deserialize scores.json");
        doc.clear();
    }

    return doc;
}

