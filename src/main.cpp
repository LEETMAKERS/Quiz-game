#include <Arduino.h>
#include <WiFi.h>
#include "server.hpp"
#include "questions.hpp"
#include "player.hpp"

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

	WiFi.setHostname("quiz-leetmakers");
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
	});
	
	server.on("/quiz/register", HTTP_GET, []() {
		serveFile("/register.html", "text/html", server);
	});

	server.on("/quiz/leader_board", HTTP_GET, []() {
		serveFile("/board.html", "text/html", server);
	});

	server.on("/quiz/scores", HTTP_GET, []() {
		JsonDocument players = get_players_scores();

		String response;
		serializeJson(players, response);

		server.send(200, "application/json", response);
	});

	server.on("/quiz_page_test.html", HTTP_GET, []() {
		serveFile("/quiz_page_test.html", "text/html", server);
	});

	server.on("/quiz/question", HTTP_GET, []() {
		int id = std::atoi(server.arg("id").c_str());

		if (players[id].selected_question < 0)
		{
			if (players[id].question_index <= 3)
			{
				int index = random()%easy.size();
				while (std::find(players[id].easy.begin(), players[id].easy.end(), index) != players[id].easy.end())
				{
					index = random()%easy.size();
				}	
				players[id].selected_question = index;
				players[id].easy.push_back(index);
			}
			else if (players[id].question_index <= 6)
			{				
				int index = random()%medium.size();
				while (std::find(players[id].medium.begin(), players[id].medium.end(), index) != players[id].medium.end())				
				{
					index = random()%medium.size();
				}	
				players[id].selected_question = index;
				players[id].medium.push_back(index);
			}
			else
			{				
				int index = random()%hard.size();
				while (std::find(players[id].hard.begin(), players[id].hard.end(), index) != players[id].hard.end())				
				{
					index = random()%hard.size();
				}
				players[id].selected_question = index;
				players[id].hard.push_back(index);
			}
		}

		Question question;

		if (players[id].question_index <= 3)
			question = easy[players[id].selected_question];
		else if (players[id].question_index <= 6)
			question = medium[players[id].selected_question];
		else
			question = hard[players[id].selected_question];

		JsonDocument doc;
		
		doc["question_index"] = players[id].question_index;
		doc["points"] = question.points;
		doc["question"] = question.question;
		doc["right"] = question.right;

		JsonArray wrong = doc["wrong"].to<JsonArray>();

		for (const auto& answer : question.wrong)
			wrong.add(answer);

		String response;
		serializeJson(doc, response);

		server.send(200, "application/json", response);
	});

	server.on("/quiz/answer", HTTP_POST, []() {
		int id = std::atoi(server.arg("id").c_str());
		String answer = server.arg("plain");

		Serial.println(id);

		int question_id = players[id].selected_question;
		bool correct = false;

		if (players[id].question_index <= 3)
		{
			int points = easy[question_id].points;
			std::string right_answer = easy[question_id].right;
			correct = (right_answer == answer.c_str());
			if (correct)
				players[id].score += points;
		}
		else if (players[id].question_index <= 6)
		{
			int points = medium[question_id].points;
			std::string right_answer = medium[question_id].right;
			correct = (right_answer == answer.c_str());
			if (correct)
				players[id].score += points;
		}
		else
		{
			int points = hard[question_id].points;
			std::string right_answer = hard[question_id].right;
			correct = (right_answer == answer.c_str());
			if (correct)
				players[id].score += points;
		}
		players[id].question_index++;
		players[id].selected_question = -1;

		JsonDocument doc;

		doc["status"] = players[id].question_index >= 10 ? "finished" : "accepted";
		doc["score"] = players[id].score;
		doc["correct"] = correct;
		doc["question_index"] = players[id].question_index;

		if (players[id].question_index >= 10)
		{			
			doc["message"] = "Quiz completed!";
			save_player(players[id]);
		}

		String response;
		serializeJson(doc, response);

		server.send(200, "application/json", response);
	});

	server.on("/quiz/post_name",  HTTP_POST, []() 
	{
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
