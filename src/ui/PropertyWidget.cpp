#include "PropertyWidget.h"
#include <QVBoxLayout>

PropertyWidget::PropertyWidget(QWidget* parent)
    : QWidget(parent)
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    m_typeLabel = new QLabel("No selection", this);
    m_detailsLabel = new QLabel("", this);
    m_detailsLabel->setWordWrap(true);
    m_layout = new QFormLayout();
    mainLayout->addWidget(m_typeLabel);
    mainLayout->addLayout(m_layout);
    mainLayout->addWidget(m_detailsLabel);
    mainLayout->addStretch();
    setMinimumWidth(250);
}

void PropertyWidget::clear()
{
    m_typeLabel->setText("No selection");
    // Удаляем все ряды формы
    while (m_layout->rowCount() > 0)
        m_layout->removeRow(0);
    m_detailsLabel->clear();
}

void PropertyWidget::setObject(std::shared_ptr<void> object)
{
    clear();
    if (!object) return;

    // Пытаемся привести к типам
    if (auto scene = std::static_pointer_cast<Scene>(object)) {
        showProperties(scene);
    } else if (auto model = std::static_pointer_cast<Model>(object)) {
        showProperties(model);
    } else if (auto mesh = std::static_pointer_cast<Mesh>(object)) {
        showProperties(mesh);
    }
}

void PropertyWidget::showProperties(std::shared_ptr<Scene> scene)
{
    m_typeLabel->setText("Scene");
    m_layout->addRow("Models", new QLabel(QString::number(scene->models().size())));
    m_layout->addRow("Lights", new QLabel(QString::number(scene->lights().size())));
    m_detailsLabel->setText("");
}

void PropertyWidget::showProperties(std::shared_ptr<Model> model)
{
    m_typeLabel->setText("Model");
    const Transform& t = model->transform();
    QMatrix4x4 m = t.matrix();
    m_layout->addRow("Position", new QLabel(QString("(%1, %2, %3)")
                    .arg(m.column(3).x()).arg(m.column(3).y()).arg(m.column(3).z())));
    m_layout->addRow("Meshes", new QLabel(QString::number(model->meshes().size())));
    m_detailsLabel->setText("");
}

void PropertyWidget::showProperties(std::shared_ptr<Mesh> mesh)
{
    m_typeLabel->setText("Mesh");
    m_layout->addRow("Vertices", new QLabel(QString::number(mesh->vertices().size())));
    m_layout->addRow("Indices", new QLabel(QString::number(mesh->indices().size())));
    const Material& mat = mesh->material();
    m_layout->addRow("Color", new QLabel(QString("(%1, %2, %3)")
                    .arg(mat.color().x()).arg(mat.color().y()).arg(mat.color().z())));
    m_layout->addRow("Has Texture", new QLabel(mat.hasTexture() ? "Yes" : "No"));
    m_detailsLabel->setText("");
}
