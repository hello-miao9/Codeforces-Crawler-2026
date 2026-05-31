//
// Created by usermm on 2026/5/1.
//

#include "http.h"
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<curl/curl.h>

typedef struct {
    char*memory;
    size_t size;
}MemoryBlock;


static size_t write_callback(
    void *contents,
    size_t size,
    size_t nmemb,
    void*userp)
{
    size_t realsize = size * nmemb;
    MemoryBlock* mem = (MemoryBlock*)userp;
    char *ptr=realloc(mem->memory,
        mem->size + realsize + 1);
    if (ptr == NULL) {return 0;}
    mem->memory = ptr;
    memcpy(&(mem->memory[mem->size]),
        contents,
        realsize);
    mem->size += realsize;
    mem->memory[mem->size]=0;
    return realsize;
}

char *http_get(const char *url) {
    CURL *curl;
    CURLcode res;
    MemoryBlock chunk;
    chunk.memory=malloc(1);
    chunk.size=0;
    curl = curl_easy_init();
    if (!curl) {return NULL;}
    curl_easy_setopt(curl, CURLOPT_URL, url);
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, (void*)&chunk);
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "libcurl-agent/1.0");
    res = curl_easy_perform(curl);
    if (res != CURLE_OK) {
        printf("curl error: %s\n", curl_easy_strerror(res));
        free(chunk.memory);
        chunk.memory=NULL;
    }
    curl_easy_cleanup(curl);
    return chunk.memory;
}