#ifndef IMAGEPROCESSING_STOPWATCH_H
#define IMAGEPROCESSING_STOPWATCH_H

#include <jni.h>
#include <string>
#include <vector>
#include <cmath>

struct CStopWatch {
    long long mStart;
    long long mEnd;

public:
    CStopWatch() {
        start();
    }

    void start() {
        mStart = gettime();
    }

    long long stop() {
        mEnd = gettime();
        return mEnd - mStart;
    }

    static long long gettime() {
        struct timeval tv;
        gettimeofday(&tv, NULL);
        return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
    }
};

#endif //IMAGEPROCESSING_STOPWATCH_H
