//
// Created by usermm on 2026/5/1.
//

#include "json_parser.h"

#include <stdio.h>
#include<stdlib.h>
#include<string.h>
#include <time.h>

#include "cJSON.h"


User parse_user_info(const char* json)
{
    User user;
    memset(&user, 0, sizeof(User));
    cJSON *root = cJSON_Parse(json);
    if(root == NULL) {
        printf("JSON parse failed\n");
        return user;
    }
    cJSON *result =cJSON_GetObjectItem(root,"result");
    cJSON *first_user =cJSON_GetArrayItem(result, 0);
    strcpy(user.handle,cJSON_GetObjectItem(first_user,"handle")->valuestring);
    strcpy(user.rank,cJSON_GetObjectItem(first_user,"rank")->valuestring);
    strcpy(user.avatar,cJSON_GetObjectItem(first_user,"avatar")->valuestring);
    user.rating =cJSON_GetObjectItem(first_user,"rating")->valueint;
    user.maxRating =cJSON_GetObjectItem(first_user,"maxRating")->valueint;
    cJSON_Delete(root);
    return user;
}


Contest* parse_contests(const char* json,int *constest_count) {
    cJSON *root = cJSON_Parse(json);
    if(root == NULL) {
        printf("JSON parse failed\n");
        return NULL;
    }
    cJSON *result =cJSON_GetObjectItem(root,"result");
    int size=cJSON_GetArraySize(result);
    *constest_count =size;
    Contest *contests=malloc(sizeof(Contest)*size);
    for(int i=0;i<size;i++) {
        cJSON *item = cJSON_GetArrayItem(result,i);
        contests[i].contestId=cJSON_GetObjectItem(item,"contestId")->valueint;
        strcpy(contests[i].contestName,cJSON_GetObjectItem(item,"contestName")->valuestring);
        contests[i].rank=cJSON_GetObjectItem(item,"rank")->valueint;
        contests[i].oldRating=cJSON_GetObjectItem(item,"oldRating")->valueint;
        contests[i].newRating = cJSON_GetObjectItem(item,"newRating")->valueint;
        contests[i].ratingUpdateTime=cJSON_GetObjectItem(item,"ratingUpdateTimeSeconds")->valueint;
        contests[i].startTimeSeconds =cJSON_GetObjectItem(item,"ratingUpdateTimeSeconds")->valueint;
        time_t t = contests[i].startTimeSeconds;
        struct tm *tm_info = localtime(&t);
        strftime(contests[i].contestTime,sizeof(contests[i].contestTime),"%Y-%m-%d",tm_info);
    }
    cJSON_Delete(root);
    return contests;
}


Submission* parse_submissions(const char* json,int *submission_count)
{
    cJSON *root = cJSON_Parse(json);
    if(root == NULL) {return NULL;}
    cJSON *result = cJSON_GetObjectItem(root,"result");
    if (result == NULL) {cJSON_Delete(root);return NULL;}
    int size = cJSON_GetArraySize(result);
    *submission_count = size;
    Submission *submissions =
        malloc(sizeof(Submission) * size);
    if (submissions == NULL) {cJSON_Delete(root);return NULL;}

    for(int i=0;i<size;i++) {
        cJSON *item = cJSON_GetArrayItem(result,i);

        // contestId
        cJSON *contestId =cJSON_GetObjectItem(item,"contestId");
        if (contestId != NULL) {submissions[i].contestId =contestId->valueint;
        } else {
            submissions[i].contestId = 0;
        }

        // submitTime
        cJSON *submitTime =cJSON_GetObjectItem(item,"creationTimeSeconds");
        if (submitTime != NULL) {submissions[i].submitTime =submitTime->valueint;
        } else {
            submissions[i].submitTime = 0;
        }

        // verdict
        cJSON *verdict =cJSON_GetObjectItem(item,"verdict");
        if (verdict != NULL &&
            verdict->valuestring != NULL) {
            strcpy(submissions[i].verdict,verdict->valuestring);
            } else {
            strcpy(submissions[i].verdict,
                   "UNKNOWN");
        }

        // problem
        cJSON *problem =cJSON_GetObjectItem(item,"problem");
        if (problem != NULL) {
            // name
            cJSON *name =cJSON_GetObjectItem(problem,"name");
            if (name != NULL &&name->valuestring != NULL) {
                strcpy(submissions[i].problemName,name->valuestring);
            } else {strcpy(submissions[i].problemName,"Unknown Problem");}

            // index
            cJSON *index =cJSON_GetObjectItem(problem,"index");
            if (index != NULL &&
                index->valuestring != NULL) {strcpy(submissions[i].problemIndex,index->valuestring);
            } else {
                strcpy(submissions[i].problemIndex,"?");
            }

            // rating
            cJSON *rating =cJSON_GetObjectItem(problem,"rating");
            if (rating != NULL) {submissions[i].problemRating =rating->valueint;
            } else {
                submissions[i].problemRating = 0;
            }
        } else {
            strcpy(submissions[i].problemName,"Unknown Problem");
            strcpy(submissions[i].problemIndex,"?");
            submissions[i].problemRating = 0;
        }
    }
    cJSON_Delete(root);
    return submissions;
}



