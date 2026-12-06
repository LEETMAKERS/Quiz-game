#include <Arduino.h>
#include <WiFi.h>
#include "server.hpp"

WebServer server(80);
std::vector<Player> players;

const char* ssid = "QUIZ";
const char* password = "quiz1337";

void setup()
{
	Serial.begin(115200);
	delay(1000);

	if (!LittleFS.begin(false)) {
		Serial.println("LittleFS mount failed");
		return ;
	}

    Serial.println("LittleFS mounted!");

	File file = LittleFS.open("/test.txt", "w");

	if (!file)
	{
		Serial.println("Can't open file");
		return ;
	}

	// mock data
	const char* json = R"rawliteral(
	{
	"players": [
		{"id": 1, "name": "Mounir", "score": 9, "totalQuestions": 10},
		{"id": 2, "name": "Youssef", "score": 8, "totalQuestions": 10},
		{"id": 3, "name": "Amine", "score": 7, "totalQuestions": 10},
		{"id": 4, "name": "Sara", "score": 10, "totalQuestions": 10},
		{"id": 5, "name": "Adam", "score": 6, "totalQuestions": 10}
	]
	}
	)rawliteral";

	file.print(json);

	file.close();

	file = LittleFS.open("/test.txt", "r");

	if (!file)
	{
		Serial.println("Can't open file");
		return ;
	}
	 while (file.available()) {
        Serial.write(file.read());
    }
	file.close();

	WiFi.mode(WIFI_AP);

	if (!WiFi.softAP(ssid, password)) 
	{
		Serial.println("Failed to create access point");
		return;
	}

	Serial.print("Access Point IP: ");
	Serial.println();
	Serial.println(WiFi.softAPIP());

	server.on("/api/data", HTTP_GET, []() {
		File file = LittleFS.open("/test.txt", "r");

		if (!file) {
			server.send(404, "text/plain", "File not found");
			return;
		}

		String content = file.readString();

		file.close();

		server.send(200, "text/plain", content);
	});

	server.on("/", HTTP_GET, []() {
		serveFile("/index.html", "text/html", server);
	});
	server.on("/register", HTTP_GET, []() {
		serveFile("/register.html", "text/html", server);
	});

	server.on("/leader_board", HTTP_GET, []() {
		serveFile("/board.html", "text/html", server);
	});
	server.on("/fetch.js", HTTP_GET, []() {
		serveFile("/fetch.js", "application/javascript", server);
	});

	server.on("/post_score", HTTP_POST, []() {});

	server.on("/post_name",  HTTP_POST, []() {
		String requestBody = server.arg("plain").c_str();
		requestBody.trim();
		if (requestBody.isEmpty()) {
		 	server.send(400, "application/json",
		 				"{\"error\":\"Name is required\"}");
		 	return;
    	}

		std::string name(requestBody.c_str());

		if (!post_name(name, players))
		{			
			for (auto &player: players)
			{
				Serial.println(player.name.c_str());
			}
			server.send(409, "application/json","{\"error\":\"Player already exists\"}");
		}
		else 
		{
			server.send(201, "application/json",
                "{\"message\":\"Player registered successfully\"}");
		}
	});

	server.begin();
}

void loop()
{
	server.handleClient();
}
