/**
 * @file Logger.h
 * @brief Простой логгер с методами для разных уровней (debug, info, warning, error).
 */

#ifndef UTILS_LOGGER_H
#define UTILS_LOGGER_H

#include <QString>

class Logger {
public:
    static void debug(const QString& msg);
    static void info(const QString& msg);
    static void warning(const QString& msg);
    static void error(const QString& msg);
};

#endif // UTILS_LOGGER_H
