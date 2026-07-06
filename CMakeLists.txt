cmake_minimum_required(VERSION 3.5)

project(MyOpenGLProject LANGUAGES CXX)

set(CMAKE_INCLUDE_CURRENT_DIR ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 COMPONENTS Widgets OpenGL REQUIRED)

include(FetchContent)
FetchContent_Declare(
    tinygltf
    GIT_REPOSITORY https://github.com/syoyo/tinygltf.git
    GIT_TAG v2.8.21
)
FetchContent_MakeAvailable(tinygltf)

set(RESOURCES resources.qrc)
qt5_add_resources(RESOURCES_RCC ${RESOURCES})

set(SOURCES
    src/app/Application.cpp
    src/app/SceneManager.cpp
    src/app/RendererInitializer.cpp
    src/app/ControllerManager.cpp
    src/app/ControllerType.h

    src/core/Camera.cpp
    src/core/Transform.cpp
    src/core/Material.cpp

    src/scene/Mesh.cpp
    src/scene/Model.cpp
    src/scene/Scene.cpp
    src/scene/Light.cpp

    src/render/ShaderProgram.cpp
    src/render/Texture.cpp
    src/render/TextureManager.cpp
    src/render/SceneRenderer.cpp
    src/render/BatchBuilder.cpp

    src/io/GLTFLoader.cpp
    src/io/GLTFBuilder.cpp

    src/input/InputHandler.cpp
    src/input/FpsCameraController.cpp
    src/input/OrbitCameraController.cpp

    src/widgets/MainWindow.cpp
    src/widgets/OGLWidget.cpp

    src/utils/Logger.cpp
    src/utils/FileUtils.cpp

    src/ui/SceneTreeModel.cpp
    src/ui/PropertyWidget.cpp

    main.cpp
    ${RESOURCES_RCC}
)

add_executable(${PROJECT_NAME} ${SOURCES})

target_include_directories(${PROJECT_NAME} PRIVATE src)
target_link_libraries(${PROJECT_NAME} PRIVATE Qt5::Widgets Qt5::OpenGL tinygltf)
