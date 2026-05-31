cmake_minimum_required(VERSION 4.2)

project(Codeforces_Rating_Clawer C)

set(CMAKE_C_STANDARD 11)

find_package(CURL REQUIRED)

add_executable(Codeforces_Rating_Clawer
        sources/main.c


        sources/model/user.h
        sources/model/contest.h
        sources/model/submission.h
        sources/model/stats.h

        sources/parser/json_parser.c
        sources/parser/json_parser.h

        sources/util/http.c
        sources/util/http.h
        sources/util/color_util.c
        sources/util/color_util.h

        sources/stats/calculate_rating_stats.c
        sources/stats/calculate_rating_stats.h
        sources/stats/count_problem_rating_stats.c
        sources/stats/count_problem_rating_stats.h
        sources/stats/calculate_upsolve_stats.c
        sources/stats/calculate_upsolve_stats.h

        sources/html/generator.c
        sources/html/generator.h

        sources/third_party/cjson/cJSON.c
        sources/stats/contest_mapper.c
        sources/stats/contest_mapper.h
        sources/model/upsolve.h
        sources/parser/api_check.c
        sources/parser/api_check.h
)

target_link_libraries(Codeforces_Rating_Clawer
        CURL::libcurl
)

target_include_directories(Codeforces_Rating_Clawer PRIVATE
        sources

        sources/model
        sources/parser
        sources/util
        sources/stats
        sources/html

        sources/third_party/cjson
)