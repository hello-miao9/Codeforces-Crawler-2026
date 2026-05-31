//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_SUBMISSION_H
#define CODEFORCES_RATING_CLAWER_SUBMISSION_H

typedef struct {
    int contestId;
    char problemName[128];
    char problemIndex[16];
    int problemRating;
    char verdict[32];
    long submitTime;
}Submission;

#endif //CODEFORCES_RATING_CLAWER_SUBMISSION_H
