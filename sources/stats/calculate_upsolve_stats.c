//
// Created by usermm on 2026/5/1.
//

#include "calculate_upsolve_stats.h"

#include <stdio.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

Upsolve* calculate_upsolve(
    Contest* contests,
    int contest_count,
    Submission* submissions,
    int submission_count) {
    Upsolve* result=malloc(sizeof(Upsolve)*contest_count);
    for(int i=0;i<contest_count;i++) {
        result[i].contestId=contests[i].contestId;
        strcpy(result[i].contestName,contests[i].contestName);
        result[i].duringSolve[0]='\0';
        result[i].upSolve[0]='\0';
        long endTime=contests[i].startTimeSeconds+contests[i].durationSeconds;
        for(int j=submission_count-1;j>=0;j--) {
            if (submissions[j].contestId!=contests[i].contestId) {
                continue;
            }
            if (strcmp(submissions[j].verdict,"OK")!=0){continue;}
            char temp[32];
            sprintf(temp,"%s",submissions[j].problemIndex);

            if (submissions[j].submitTime<=endTime+5*60*60) {
                if (strstr(result[i].duringSolve,temp)==NULL) {
                    strcat(result[i].duringSolve,temp);
                    strcat(result[i].duringSolve," ");
                }
            }else{
                if (strstr(result[i].upSolve,temp)==NULL) {
                    strcat(result[i].upSolve,temp);
                    strcat(result[i].upSolve," ");
                    }
                }
            }
        }
    return result;
}
