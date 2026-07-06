/**
 * @file PropertyWidget.h
 * @brief Виджет отображения свойств выбранного объекта сцены.
 */

#ifndef UI_PROPERTYWIDGET_H
#define UI_PROPERTYWIDGET_H

#include <QWidget>
#include <QFormLayout>
#include <QLabel>
#include <memory>
#include "scene/Scene.h"

class PropertyWidget : public QWidget {
    Q_OBJECT
public:
    explicit PropertyWidget(QWidget* parent = nullptr);

public slots:
    void setObject(std::shared_ptr<void> object);

private:
    QFormLayout* m_layout;
    QLabel* m_typeLabel;
    QLabel* m_detailsLabel;

    void clear();
    void showProperties(std::shared_ptr<Scene> scene);
    void showProperties(std::shared_ptr<Model> model);
    void showProperties(std::shared_ptr<Mesh> mesh);
};

#endif // UI_PROPERTYWIDGET_H
