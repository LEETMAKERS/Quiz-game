#pragma once
#include <Arduino.h>
#include <string>
#include <vector>

struct Player
{
    std::string name;
    int score = 0;
    String      id;

    int questions[10];
    int question_index = 0;

    bool playing = true;
};

