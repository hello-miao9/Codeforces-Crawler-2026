//
// Created by usermm on 2026/5/1.
//

#include "count_problem_rating_stats.h"

#include <string.h>
#include <time.h>
#include <stdio.h>

void count_problem_rating(
    Submission* submissions,
    int submission_count,
    RatingBucket buckets[],
    int* bucket_count,
    long time_limit) {
    *bucket_count = 0;
    long now=time(NULL);
    for(int i=0;i<submission_count;i++) {
        if (strcmp(submissions[i].verdict,"OK")!=0){continue;}
        if(submissions[i].problemRating==0){continue;}
        if (time_limit!=0) {
            if (now-submissions[i].submitTime>time_limit) {continue;}
        }
        int rating=submissions[i].problemRating;
        int found=0;
        for (int j=0;j<*bucket_count;j++) {
            if (buckets[j].rating==rating) {
                buckets[j].count++;
                found=1;
                break;
            }
        }
        if (!found) {
            buckets[*bucket_count].rating=rating;
            buckets[*bucket_count].count=1;
            (*bucket_count)++;
        }
    }

}