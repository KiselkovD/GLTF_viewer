#include "Logger.h"
#include <QDebug>

void Logger::debug(const QString& msg) { qDebug() << msg; }
void Logger::info(const QString& msg) { qInfo() << msg; }
void Logger::warning(const QString& msg) { qWarning() << msg; }
void Logger::error(const QString& msg) { qCritical() << msg; }
