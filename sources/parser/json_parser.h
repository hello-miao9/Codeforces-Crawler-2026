//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_JSON_PARSER_H
#define CODEFORCES_RATING_CLAWER_JSON_PARSER_H

#include "user.h"
#include "contest.h"
#include "submission.h"
#include "stats.h"

User parse_user_info(const char* json);
Contest* parse_contests(const char* json,int*constest_count);
Submission* parse_submissions(const char* json,int*submission_count);
Stats parse_stats(
    Contest* contests,
    int contest_count,
    Submission* submissions,
    int submission_count
);

#endif //CODEFORCES_RATING_CLAWER_JSON_PARSER_H
