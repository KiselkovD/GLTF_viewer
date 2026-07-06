/**
 * @file GLTFLoader.h
 * @brief Загрузчик моделей в формате glTF/GLB.
 */

#ifndef IO_GLTFLOADER_H
#define IO_GLTFLOADER_H

#include "io/IModelLoader.h"
#include "io/GLTFBuilder.h"

/**
 * @class GLTFLoader
 * @brief Реализация интерфейса IModelLoader для формата glTF.
 */
class GLTFLoader : public IModelLoader {
public:
    /**
     * @brief Загружает модель из файла.
     * @param path Путь к файлу (.glb или .gltf).
     * @return Структура LoadResult с флагом успеха и собранной сценой.
     */
    LoadResult load(const std::string& path) override;
};

#endif // IO_GLTFLOADER_H
