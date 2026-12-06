#include <Arduino.h>
#include <WiFi.h>
#include "server.hpp"

WebServer server(80);
std::vector<Player> players;

const char* ssid = "QUIZ";
const char* password = "quiz1337";

int player_id = 0;

void setup()
{
	Serial.begin(115200);
	delay(1000);

	if (!LittleFS.begin(false)) {
		Serial.println("LittleFS mount failed");
		return ;
	}

    Serial.println("LittleFS mounted!");

	WiFi.mode(WIFI_AP);

	if (!WiFi.softAP(ssid, password)) 
	{
		Serial.println("Failed to create access point");
		return;
	}

	Serial.print("Access Point IP: ");
	Serial.println();
	Serial.println(WiFi.softAPIP());

	server.on("/", HTTP_GET, []() {
		serveFile("/index.html", "text/html", server);
	});

	server.on("/quiz/register", HTTP_GET, []() {
		serveFile("/register.html", "text/html", server);
	});

	server.on("/quiz/leader_board", HTTP_GET, []() {
		serveFile("/board.html", "text/html", server);
	});

	server.on("/quiz/results", HTTP_GET, []() {
		// Need a page for the player's result
	});

	server.on("/quiz/answer", HTTP_POST, []() {
		int id = std::atoi(server.arg("id").c_str());
		
		if  (players[id].question_index < 10)
			players[id].question_index++;
		else
		{
			server.send(200, "application/json",
				"{\"status\":\"finished\", \"message\":\"Quiz completed! Redirecting to your results...\"}");
		}

		// check here if answer is correct or not and calculate the score accordingly
	});

	server.on("/quiz/post_name",  HTTP_POST, []() {
		String requestBody = server.arg("plain").c_str();
		requestBody.trim();
		if (requestBody.isEmpty()) {
		 	server.send(400, "application/json", "{\"error\":\"Name is required\"}");
		 	return;
    	}

		std::string name(requestBody.c_str());

		if (!post_name(name, players, player_id))
		{			
			for (auto &player: players)
			{
				Serial.println(player.name.c_str());
			}
			server.send(409, "application/json","{\"error\":\"Player already exists\"}");
		}
		else
		{
			player_id++;
			server.send(201, "text/plain", players[players.size() - 1].id.c_str());
		}
	});

	server.begin();
}

void loop()
{
	server.handleClient();
}
