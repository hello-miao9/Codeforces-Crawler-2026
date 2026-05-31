//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_UPSOLVE_STATS_H
#define CODEFORCES_RATING_CLAWER_UPSOLVE_STATS_H

#include "contest.h"
#include "submission.h"
#include "upsolve.h"

Upsolve* calculate_upsolve(
    Contest* contest,
    int contest_count,
    Submission* submissions,
    int submission_count);

#endif //CODEFORCES_RATING_CLAWER_UPSOLVE_STATS_H
