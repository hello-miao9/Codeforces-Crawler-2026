//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_RATING_STATS_H
#define CODEFORCES_RATING_CLAWER_RATING_STATS_H

#include "stats.h"
#include "user.h"
#include "contest.h"
#include "submission.h"

Stats calculate_stats(
    Contest* contests,
    int contest_count
    );

#endif //CODEFORCES_RATING_CLAWER_RATING_STATS_H
