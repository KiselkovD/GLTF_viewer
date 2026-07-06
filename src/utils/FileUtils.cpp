#include "FileUtils.h"

bool FileUtils::exists(const QString& path) {
    return QFile::exists(path);
}
