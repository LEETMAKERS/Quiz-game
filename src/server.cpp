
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

bool post_name(std::string &name, std::vector<Player> &players)
{
    if (check_name(name, players))
    {
        players.push_back({name, 0});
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
