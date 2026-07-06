/**
 * @file main.cpp
 * @brief Точка входа в приложение. Создаёт главное окно и экземпляр Application.
 */

#include <QApplication>
#include "widgets/MainWindow.h"
#include "app/Application.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow window;
    window.resize(800, 800);
    auto appInstance = std::make_unique<Application>(QPointer<OGLWidget>(window.glWidget()));
    window.setApplication(appInstance.get());
    // Передаём указатель на Application в OGLWidget
    window.glWidget()->setApplication(appInstance.get());
    window.show();
    return app.exec();
}
