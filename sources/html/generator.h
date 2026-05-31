//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_GENERATOR_H
#define CODEFORCES_RATING_CLAWER_GENERATOR_H

#include <stdio.h>

#include "user.h"
#include "contest.h"
#include "stats.h"
#include "upsolve.h"
#include "count_problem_rating_stats.h"

void generate_html(
    const char* filename,
    User user,
    Contest* contest,
    int contest_count,
    Stats stats,
    Upsolve* upsolves,
    RatingBucket* all_buckets, int all_count,
    RatingBucket* y365_buckets, int y365_count,
    RatingBucket* d180_buckets, int d180_count,
    RatingBucket* m30_buckets, int m30_count
    );

void generate_index_begin(FILE*fp);
void generate_index_user(
    FILE *fp,
    User user,
    Stats stats
);
void generate_index_end(FILE*fp);

void generate_index_error(FILE*fp,const char* handle);


#endif //CODEFORCES_RATING_CLAWER_GENERATOR_H
