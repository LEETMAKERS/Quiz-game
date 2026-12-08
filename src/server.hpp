#pragma once
#include <string>
#include <vector>
#include "player.hpp"
#include <WebServer.h>

bool check_name(std::string &name, std::vector<Player> &players);
void serveFile(const char* path, const char* contentType, WebServer &server);
bool post_name(std::string &name, std::vector<Player> &players, int player_id);
JsonDocument get_players_scores();
