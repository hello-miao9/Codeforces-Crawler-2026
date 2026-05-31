//
// Created by usermm on 2026/5/1.
//

#include "generator.h"

#include <stdio.h>

#include "color_util.h"
#include "count_problem_rating_stats.h"

void generate_html(
    const char* filename,
    User user,
    Contest* contests,
    int contest_count,
    Stats stats,
    Upsolve* upsolves,
    RatingBucket* all_buckets, int all_count,
    RatingBucket* y365_buckets, int y365_count,
    RatingBucket* d180_buckets, int d180_count,
    RatingBucket* m30_buckets, int m30_count)
{
    FILE*fp=fopen(filename,"w");
    if (fp==NULL) {
        printf("html creat failed\n");
        return;
    }
    fprintf(fp,
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<meta charset='utf-8'>"
        "<title>CF Report</title>"
        "<script src='https://cdn.jsdelivr.net/npm/echarts/dist/echarts.min.js'></script>"
        "</head>"
        "<body style='font-family:Arial;padding:20px;background:#f5f5f5;text-align:center;'>");


    //用户展示
    fprintf(fp,
        "<div style='background:white;"
        "width:420px;"
        "margin:20px auto;"
        "padding:20px;"
        "border-radius:12px;"
        "box-shadow:0 2px 10px rgba(0,0,0,0.1);'>");
    fprintf(fp,
        "<h1 style='color:%s;margin-bottom:10px;'>%s</h1>",
        get_rating_color(user.rating),
        user.handle);
    fprintf(fp,
        "<img src='%s' width='100' "
        "style='border-radius:50%%;'><br><br>",
        user.avatar);
    fprintf(fp,
        "<p>Rating : "
        "<span style='color:%s;font-weight:bold;'>%d</span>"
        "</p>",
        get_rating_color(user.rating),
        user.rating);
    fprintf(fp,
        "<p>Rank : %s</p>",
        user.rank);
    fprintf(fp,
        "<hr>");
    fprintf(fp,
        "<p>Contest Count : %d</p>",
        stats.contestCount);
    fprintf(fp,
        "<p>Max Rating : %d</p>",
        user.maxRating);
    fprintf(fp,
        "<p>Contest(180 days) : %d</p>",
        stats.recentContestCount180);
    fprintf(fp,
        "<p>Max Rating(180 days) : %d</p>",
        stats.recentMaxRating180);
    fprintf(fp,"</div>");


    //比赛和补题情况
    fprintf(fp,
        "<h2>Contest & Upsolve</h2>"

        "<div style='height:550px;"
        "overflow:auto;"
        "border:1px solid #ccc;"
        "width:50%;"
        "margin:auto;"
        "background:white;'>"

        "<table border='1' "
        "cellspacing='0' "
        "cellpadding='8' "
        "style='border-collapse:collapse;width:100%;'>"

        "<tr style='background:#f2f2f2;'>"

        "<th>Contest</th>"
        "<th>Time</th>"
        "<th>Rank</th>"
        "<th>Old</th>"
        "<th>New</th>"
        "<th>During</th>"
        "<th>Upsolve</th>"
        "</tr>");

    for (int i=contest_count-1;i>=0;i--) {
        fprintf(fp,
            "<tr>"
            "<td style='max-width:300px;word-break:break-all;'>%s</td>"
            "<td>%s</td>"
            "<td>%d</td>"
            "<td style='color:%s;font-weight:bold;'>%d</td>"
            "<td style='color:%s;font-weight:bold;'>%d</td>"
            "<td>%s</td>"
            "<td>%s</td>"
            "</tr>",
            contests[i].contestName,
            contests[i].contestTime,
            contests[i].rank,
            get_rating_color(contests[i].oldRating),
            contests[i].oldRating,
            get_rating_color(contests[i].newRating),
            contests[i].newRating,
            upsolves[i].duringSolve,
            upsolves[i].upSolve);
    }
    fprintf(fp,"</table></div>");


    //直方图
    fprintf(fp,
"<div style='width:95%%;margin:20px auto;text-align:center;'>"

"<h2>Rating Histogram</h2>"

"<div>"
"  <button onclick=\"setData('all')\">全部</button>"
"  <button onclick=\"setData('y365')\">365天</button>"
"  <button onclick=\"setData('d180')\">180天</button>"
"  <button onclick=\"setData('m30')\">30天</button>"
"</div>"

"<div id='chart' style='width:1200px;height:650px;margin:0 auto;'></div>"

"<script src='https://cdn.jsdelivr.net/npm/echarts/dist/echarts.min.js'></script>"
"<script>"
"const chart = echarts.init(document.getElementById('chart'));"
"const data = {"
);

    fprintf(fp, "all:[");
    for (int i = 0; i < all_count; i++) {
        fprintf(fp, "{rating:%d,count:%d},",
            all_buckets[i].rating,
            all_buckets[i].count);
    }
    fprintf(fp, "],");

    fprintf(fp, "y365:[");
    for (int i = 0; i < y365_count; i++) {
        fprintf(fp, "{rating:%d,count:%d},",
            y365_buckets[i].rating,
            y365_buckets[i].count);
    }
    fprintf(fp, "],");

    fprintf(fp, "d180:[");
    for (int i = 0; i < d180_count; i++) {
        fprintf(fp, "{rating:%d,count:%d},",
            d180_buckets[i].rating,
            d180_buckets[i].count);
    }
    fprintf(fp, "],");

    fprintf(fp, "m30:[");
    for (int i = 0; i < m30_count; i++) {
        fprintf(fp, "{rating:%d,count:%d},",
            m30_buckets[i].rating,
            m30_buckets[i].count);
    }
    fprintf(fp, "],");

    fprintf(fp,
    "};"

    "function toChart(arr){"
    "  arr = arr.slice().sort((a,b)=>a.rating-b.rating);"
    "  return {"
    "    x: arr.map(e=>e.rating),"
    "    y: arr.map(e=>e.count)"
    "  };"
    "}"

    "function render(type){"
    "  const d = toChart(data[type]);"
    "  chart.setOption({"
    "    tooltip:{},"
    "grid:{left:'10%%',right:'10%%',containLabel:true},"
    "    xAxis:{type:'category',data:d.x,name:'Rating'},"
    "    yAxis:{type:'value',name:'Count'},"

    "    series:[{"
    "      type:'bar',"
    "      data:d.y,"
    "      itemStyle:{"
    "        color:function(params){"
    "          const r = d.x[params.dataIndex];"
    "          if(r < 1200) return 'dimgray';"
    "          if(r < 1400) return 'forestgreen';"
    "          if(r < 1600) return 'teal';"
    "          if(r < 1900) return 'royalblue';"
    "          if(r < 2100) return 'darkorchid';"
    "          if(r < 2400) return 'darkorange';"
    "          return 'crimson';"
    "        }"
    "      }"
    "    }]"

    "  });"
    "}"

    "function setData(t){render(t);}"
    "render('all');"
    "</script>"
    "</div>"
    );
}



//多用户展示
void generate_index_begin(FILE *fp)
{
    fprintf(fp,
        "<!DOCTYPE html>"
        "<html>"
        "<head>"
        "<meta charset='utf-8'/>"
        "<title>CF Users</title>"
        "</head>"

        "<body style='font-family:Arial;"
        "background:#f5f5f5;"
        "padding:20px;'>"

        "<h1 style='text-align:center'>"
        "Codeforces Users"
        "</h1>"

        "<table border='1' "
        "cellspacing='0' "
        "cellpadding='10' "

        "style='width:70%%;"
        "margin:auto;"
        "background:white;"
        "border-collapse:collapse;'>"

        "<tr style='background:#eeeeee;'>"

        "<th>User</th>"
        "<th>Rating</th>"
        "<th>Rank</th>"
        "<th>Contest</th>"
        "<th>Max Rating</th>"
        "<th>Contest(180)</th>"
        "<th>Max Rating(180)</th>"

        "</tr>"
        );
}
void generate_index_user(FILE *fp,User user,Stats stats)
{
    fprintf(fp,
        "<tr>"
        "<td>"
        "<a href='%s.html' "
        "style='color:%s;"
        "font-weight:bold;"
        "text-decoration:none;'>"
        "%s"
        "</a>"
        "</td>"
        "<td style='color:%s;font-weight:bold;'>%d</td>"
        "<td>%s</td>"
        "<td>%d</td>"
        "<td>%d</td>"
        "<td>%d</td>"
        "<td>%d</td>"
        "</tr>",

        user.handle,
        get_rating_color(user.rating),
        user.handle,

        get_rating_color(user.rating),
        user.rating,

        user.rank,
        stats.contestCount,
        user.maxRating,
        stats.recentContestCount180,
        stats.recentMaxRating180
        );
}
void generate_index_error(FILE *fp,const char* handle) {
    fprintf(fp,
        "<tr style='background:#fff0f0;'>"
        "<td style='color:#ff4d4f;"
        "font-weight:bold;'>"
        "%s"
        "</td>"
        "<td colspan='6' "
        "style='color:#ff4d4f;'>"
        "该用户不存在"
        "</td>"
        "</tr>",
        handle
        );
};
void generate_index_end(FILE *fp)
{
    fprintf(fp,
        "</table>"
        "</body>"
        "</html>");
}

