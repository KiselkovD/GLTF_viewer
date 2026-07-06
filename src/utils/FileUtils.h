/**
 * @file FileUtils.h
 * @brief Утилиты для работы с файлами (проверка существования).
 */

#ifndef UTILS_FILEUTILS_H
#define UTILS_FILEUTILS_H

#include <QString>
#include <QFile>

class FileUtils {
public:
    static bool exists(const QString& path);
};

#endif // UTILS_FILEUTILS_H
