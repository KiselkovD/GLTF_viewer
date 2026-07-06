/**
 * @file MainWindow.h
 * @brief Главное окно приложения, содержит дерево сцены и OpenGL-виджет.
 */

#ifndef WIDGETS_MAINWINDOW_H
#define WIDGETS_MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QComboBox>
#include <QProgressDialog>
#include <QSplitter>
#include <QTreeView>
#include <QLabel>
#include <QPointer>
#include "widgets/OGLWidget.h"
#include "ui/SceneTreeModel.h"
#include "ui/PropertyWidget.h"

/**
 * @class MainWindow
 * @brief Главное окно с интерфейсом загрузки, управления и отображения сцены.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    OGLWidget* glWidget() const { return m_glWidget; }
    void setApplication(QPointer<Application> app) { m_app = app; }

protected:
    /** Поддержка перетаскивания файлов .glb/.gltf. */
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private slots:
    void onLoadButtonClicked();
    void onModelLoaded(bool success, const QString& error);
    void onControllerChanged(int index);
    void updateSceneInfo(); // обновление FPS и статистики

private:
    OGLWidget *m_glWidget;
    QPointer<Application> m_app;

    QSplitter* m_splitter;
    QTreeView* m_treeView;
    SceneTreeModel* m_treeModel;
    PropertyWidget* m_propertyWidget;
    QComboBox* m_controllerCombo;
    QProgressDialog* m_progressDialog = nullptr;
    QLabel* m_infoLabel = nullptr;
    QTimer* m_infoTimer = nullptr;

    void loadModelFromPath(const QString& path);
};

#endif // WIDGETS_MAINWINDOW_H
