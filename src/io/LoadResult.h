/**
 * @file LoadResult.h
 * @brief Структура результата загрузки модели.
 */

#ifndef IO_LOADRESULT_H
#define IO_LOADRESULT_H

#include <memory>
#include <QString>
#include "scene/Scene.h"

struct LoadResult {
    bool success;
    QString errorMessage;
    std::shared_ptr<Scene> scene;
};

#endif // IO_LOADRESULT_H
