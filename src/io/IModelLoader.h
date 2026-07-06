/**
 * @file IModelLoader.h
 * @brief Интерфейс для загрузчиков 3D-моделей.
 */

#ifndef IO_IMODELLOADER_H
#define IO_IMODELLOADER_H

#include <string>
#include "io/LoadResult.h"

class IModelLoader {
public:
    virtual ~IModelLoader() = default;
    virtual LoadResult load(const std::string& path) = 0;
};

#endif // IO_IMODELLOADER_H
