// TypeSwitch.h
#pragma once

#include <vector>
#include <string>
#include <ctime>
#include <iomanip>
#include <chrono>
#include <sstream>

using std::vector;
using TimePoint = std::chrono::system_clock::time_point;

// 将time_point转换为MySQL datetime字符串
inline std::string timePointToMySQLDateTime(const TimePoint& tp) {
    std::time_t t = std::chrono::system_clock::to_time_t(tp);

#ifdef _WIN32
    // Windows使用localtime_s
    std::tm tm;
    localtime_s(&tm, &t);
#else
    // Linux使用localtime
    std::tm tm = *std::localtime(&t);
#endif

    std::ostringstream oss;
    oss << std::put_time(&tm, "%Y-%m-%d %H:%M:%S");
    return oss.str();
}

// 从MySQL datetime字符串转换为time_point
inline TimePoint mysqlDateTimeToTimePoint(const std::string& mysqlDateTime) {
    std::tm tm = {};
    std::istringstream iss(mysqlDateTime);
    iss >> std::get_time(&tm, "%Y-%m-%d %H:%M:%S");

    if (iss.fail()) {
        // 返回当前时间作为默认值
        return std::chrono::system_clock::now();
    }

    std::time_t t = std::mktime(&tm);
    return std::chrono::system_clock::from_time_t(t);
}