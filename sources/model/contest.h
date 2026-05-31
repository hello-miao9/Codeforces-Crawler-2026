//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_CONTEST_H
#define CODEFORCES_RATING_CLAWER_CONTEST_H

typedef struct {
    int contestId;
    char contestName[128];
    int rank;
    int oldRating;
    int newRating;
    long ratingUpdateTime;
    long startTimeSeconds;
    long durationSeconds;
    char contestTime [64];
}Contest;

#endif //CODEFORCES_RATING_CLAWER_CONTEST_H
