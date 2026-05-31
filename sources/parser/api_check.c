//
// Created by usermm on 2026/5/20.
//
#include <string.h>

#include "cJSON.h"
#include "api_check.h"

int api_success(const char *json) {
    cJSON *root = cJSON_Parse(json);
    if (root==NULL) {return 0;}
    cJSON* status = cJSON_GetObjectItem(root, "status");
    if (status==NULL||status->valuestring==NULL) {
        cJSON_Delete(root);
        return 0;
    }
    int ok=strcmp(status->valuestring,"OK")==0;
    cJSON_Delete(root);
    return ok;
};