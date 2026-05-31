//
// Created by usermm on 2026/5/1.
//

#include "contest_mapper.h"

#include<string.h>

#include "cJSON.h"

void fill_contest_time(Contest* contests,int contest_count,const char* contest_json) {
    cJSON* root = cJSON_Parse(contest_json);
    cJSON* result=cJSON_GetObjectItemCaseSensitive(root,"result");
    int total=cJSON_GetArraySize(result);
    for(int i=0;i<contest_count;i++) {
        for(int j=0;j<total;j++) {
            cJSON* item=cJSON_GetArrayItem(result,j);
            int contestId=cJSON_GetObjectItem(item,"id")->valueint;
            if (contestId==contests[i].contestId) {
                contests[i].startTimeSeconds=cJSON_GetObjectItem(item,"startTimeSeconds")->valueint;
                contests[i].durationSeconds=cJSON_GetObjectItem(item,"durationSeconds")->valueint;
                break;
            }
        }
    }
    cJSON_Delete(root);
}