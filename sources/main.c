#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "api_check.h"
#include "user.h"
#include "contest.h"
#include "submission.h"
#include "calculate_rating_stats.h"
#include "color_util.h"
#include "generator.h"
#include "stats/contest_mapper.h"
#include "upsolve.h"
#include "calculate_upsolve_stats.h"

#include "http.h"
#include "json_parser.h"
#include "count_problem_rating_stats.h"
#include "util/http.h"
#define DAY_SECONDS (24*60*60)

void trim_newline(char* str) {int len = strlen(str);if (len>0&&str[len-1]=='\n') str[len-1]='\0';}
int main() {
    FILE *uf=fopen("data/user.txt","r");
    FILE *index_fp=fopen("index.html","w");
    if (index_fp == NULL) {
        printf("index.html create failed\n");
        return 1;
    }
    if (uf==NULL) {printf("users.txt open failed\n"); return 1;}
    generate_index_begin(index_fp);
    char handle[128];

    const char* contest_url ="https://codeforces.com/api/contest.list";
    char* contest_json = http_get(contest_url);
    if (contest_json == NULL) {
        printf("contest.list request failed\n");
        return 1;
    }

    while (fgets(handle,sizeof(handle),uf)) {
        trim_newline(handle);

    char url[512];
    sprintf(url,"https://codeforces.com/api/user.info?handles=%s",handle);
    char*json=http_get(url);
        if (json == NULL) {
            printf("[ERROR] Network request failed\n", handle);
            continue;
        }
        if (!api_success(json)) {
            generate_index_error(index_fp, handle);
            printf("[ERROR] User not found : %s\n", handle);
            free(json);
            continue;
        }
        User user=parse_user_info(json);
    printf("Handle     : %s\n",user.handle);
    printf("Rating     : %d\n",user.rating);
    printf("Rank       : %s\n",user.rank);
    printf("Avatar     : %s\n", user.avatar);
    printf("Max Rating : %d\n", user.maxRating);


    char rating_url[512];
    sprintf(rating_url,"https://codeforces.com/api/user.rating?handle=%s",handle);
    char*rating_json=http_get(rating_url);
    int contest_count=0;
    Contest* contests=parse_contests(rating_json,&contest_count);
    printf("\nContest Count : %d\n",contest_count);
        int show_contest = contest_count < 5 ? contest_count : 5;
    for (int i=0;i<show_contest;i++) {
        printf("\nContest[i]  : %s\n",contests[i].contestName);
        printf("Rank        :%d\n",contests[i].rank);
        printf("Rating      : %d -> %d\n",contests[i].oldRating,contests[i].newRating);
        printf("CF Color    : %s\n",get_rating_color(contests[i].newRating));
    }
        fill_contest_time(contests,contest_count,contest_json);


    char status_url[512];
    sprintf(status_url,"https://codeforces.com/api/user.status?handle=%s",handle);
    char*status_json=http_get(status_url);
    int submission_count=0;
    Submission* submissions=parse_submissions(status_json,&submission_count);
    printf("\nSubmission Count : %d\n",submission_count);
        int show_submission =submission_count < 5 ? submission_count : 5;
    for (int i=0;i<show_submission;i++) {
        printf("\nSubmission[i]  : %s %s\n",submissions[i].problemIndex,submissions[i].problemName);
        printf("Verdict        : %s\n",submissions[i].verdict);
        printf("problemRating  : %d\n",submissions[i].problemRating);
    }


    Stats stats=calculate_stats(contests,contest_count);
    printf("\n==== Stats ====\n");
    printf("Contest Count       : %d\n",stats.contestCount);
    printf("Contest(180 days)   : %d\n",stats.recentContestCount180);
    printf("Max Rating(180)     : %d\n",stats.recentMaxRating180);

        Upsolve* upsolves=calculate_upsolve(contests,contest_count,submissions,submission_count);
    //printf("upsolve parsed\n");

    /*
    printf("\n==== Upsolve ====\n");
    for (int i = 0; i < 5; i++) {
        printf("\nContest : %s\n",upsolves[i].contestName);
        printf("During : %s\n",upsolves[i].duringSolve);
        printf("Upsolve : %s\n",upsolves[i].upSolve);
    }*/

    printf("Color       : %s\n",get_rating_color(user.rating));
        generate_index_user(index_fp,user,stats);
        //printf("Before generate_html\n");

    RatingBucket all_buckets[128];
    RatingBucket y365_buckets[128];
    RatingBucket d180_buckets[128];
    RatingBucket m30_buckets[128];
    int all_count=0;
    int y365_count=0;
    int d180_count=0;
    int m30_count=0;
    count_problem_rating(submissions,submission_count,all_buckets,&all_count,0);
    count_problem_rating(submissions,submission_count,y365_buckets,&y365_count,365*DAY_SECONDS);
    count_problem_rating(submissions,submission_count,d180_buckets,&d180_count,180*DAY_SECONDS);
    count_problem_rating(submissions,submission_count,m30_buckets,&m30_count,30*DAY_SECONDS);

    char html_name[256];
    sprintf(html_name,"%s.html",handle);
    generate_html(html_name,user,contests,contest_count,stats,upsolves,
        all_buckets,all_count,
        y365_buckets,y365_count,
        d180_buckets,d180_count,
        m30_buckets,m30_count);


        printf("%s.html generated\n", handle);
        printf("----------------------------------------\n\n");

    free(contests);
    free(rating_json);

    free(submissions);
    free(status_json);

    free(json);
    free(upsolves);
 }
    free(contest_json);
    generate_index_end(index_fp);
    fclose(index_fp);
    fclose(uf);
}