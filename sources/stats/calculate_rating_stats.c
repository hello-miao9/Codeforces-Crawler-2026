//
// Created by usermm on 2026/5/1.
//

#include "calculate_rating_stats.h"

#include <stdio.h>
#include <time.h>
#include <string.h>
#include <stddef.h>

Stats calculate_stats(Contest *contests,int contest_count) {
    Stats stats;

    stats.totalSolved=0;
    stats.totalUpsolved=0;
    stats.contestCount=contest_count;

    stats.recentContestCount180=0;
    stats.recentMaxRating180=0;

    long now=time(NULL);
    long days180=180L*24*60*60;

    for(int i=0;i<contest_count;i++) {
        if (now-contests[i].ratingUpdateTime<=days180) {
            stats.recentContestCount180++;
            if (contests[i].newRating>stats.recentMaxRating180) {
                stats.recentMaxRating180=contests[i].newRating;
            }
        }
    }

    return stats;
}