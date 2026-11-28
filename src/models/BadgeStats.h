#pragma once

// What a badge needs to know to decide whether it has been earned.
struct BadgeStats {
    int posts = 0;
    int followers = 0;
    int streakDays = 0;
    int likesReceived = 0;
};
