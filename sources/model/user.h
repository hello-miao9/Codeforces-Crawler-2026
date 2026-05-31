//
// Created by usermm on 2026/5/1.
//

#ifndef CODEFORCES_RATING_CLAWER_USER_H
#define CODEFORCES_RATING_CLAWER_USER_H

typedef struct {
    char handle[64];
    int rating;
    char rank[64];
    char avatar[256];
    int maxRating;
}User;

#endif //CODEFORCES_RATING_CLAWER_USER_H
