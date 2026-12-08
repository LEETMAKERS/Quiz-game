#pragma once
#include <Arduino.h>
#include <string>
#include <vector>
#include <LittleFS.h>
#include <ArduinoJson.h>

struct Player
{
    std::string name;
    int score = 0;
    String      id;

    int questions[10];
    int question_index = 0;

    int selected_question = -1;

    std::vector<int>    easy;
    std::vector<int>    medium;
    std::vector<int>    hard;

    bool playing = true;
};

bool save_player(const Player& player);
