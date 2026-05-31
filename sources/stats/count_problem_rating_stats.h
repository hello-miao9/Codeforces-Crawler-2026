//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_PROBLEM_STATS_H
#define CODEFORCES_RATING_CLAWER_PROBLEM_STATS_H

#include "submission.h"
typedef struct {
    int rating;
    int count;
}RatingBucket;

void count_problem_rating(
    Submission* submissions,
    int submission_count,
    RatingBucket buckets[],
    int* bucket_count,
    long time_limit);

#endif //CODEFORCES_RATING_CLAWER_PROBLEM_STATS_H
