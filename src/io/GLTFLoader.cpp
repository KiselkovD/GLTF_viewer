#include "GLTFLoader.h"
#include <tiny_gltf.h>
#include <QDebug>

/**
 * @brief Рекурсивно проверяет наличие мешей в сцене.
 */
static bool hasMeshesRecursive(const std::shared_ptr<Scene>& scene) {
    if (!scene) return false;
    if (!scene->models().empty()) return true;
    for (const auto& sub : scene->subScenes()) {
        if (hasMeshesRecursive(sub)) return true;
    }
    return false;
}

LoadResult GLTFLoader::load(const std::string& path) {
    LoadResult result;
    result.success = false;

    tinygltf::TinyGLTF loader;
    tinygltf::Model model;
    std::string err, warn;

    // Автоматически определяем формат по расширению.
    bool ret = false;
    if (path.size() > 4 && path.substr(path.size()-4) == ".glb")
        ret = loader.LoadBinaryFromFile(&model, &err, &warn, path);
    else
        ret = loader.LoadASCIIFromFile(&model, &err, &warn, path);

    if (!ret) {
        result.errorMessage = QString::fromStdString(err);
        qCritical() << "Failed to load GLTF:" << result.errorMessage;
        return result;
    }
    if (!warn.empty())
        qWarning() << "GLTF warnings:" << QString::fromStdString(warn);

    // Строим внутреннее представление сцены.
    GLTFBuilder builder;
    result.scene = builder.build(model);

    // Проверяем, что есть хотя бы одна геометрия.
    if (!hasMeshesRecursive(result.scene)) {
        result.errorMessage = "No meshes found in model";
        return result;
    }

    result.success = true;
    return result;
}
