#include "SceneTreeModel.h"
#include <QDebug>

SceneTreeModel::SceneTreeModel(std::shared_ptr<Scene> scene, QObject* parent)
    : QAbstractItemModel(parent)
    , m_root(std::make_unique<Node>(Node{Node::SceneNode, nullptr, nullptr, nullptr, nullptr, nullptr}))
{
    setScene(scene);
}


SceneTreeModel::~SceneTreeModel() = default;


void SceneTreeModel::setScene(std::shared_ptr<Scene> scene)
{
    beginResetModel();
    m_scene = scene;
    if (m_root) {
        m_root->children.clear(); // уникальные указатели сами удалятся
    }
    if (m_scene) {
        buildNode(m_root.get(), m_scene);
    }
    endResetModel();
}


void SceneTreeModel::buildNode(Node* parent, std::shared_ptr<Scene> scene)
{
    // Сначала под-сцены
    for (auto& sub : scene->subScenes()) {
        auto child = std::make_unique<Node>(Node{Node::SubSceneNode, nullptr, sub, nullptr, nullptr, parent});
        Node* childPtr = child.get();
        parent->children.push_back(std::move(child));
        buildNode(childPtr, sub, true);
    }
    // Потом модели (если есть)
    for (auto& model : scene->models()) {
        auto child = std::make_unique<Node>(Node{Node::ModelNode, nullptr, nullptr, model, nullptr, parent});
        Node* childPtr = child.get();
        parent->children.push_back(std::move(child));
        buildNode(childPtr, model);
    }
}


void SceneTreeModel::buildNode(Node* parent, std::shared_ptr<Scene> subScene, bool /*isSubScene*/)
{
    // Для под-сцены отображаем её модели
    for (auto& model : subScene->models()) {
        auto child = std::make_unique<Node>(Node{Node::ModelNode, nullptr, nullptr, model, nullptr, parent});
        Node* childPtr = child.get();
        parent->children.push_back(std::move(child));
        buildNode(childPtr, model);
    }
}


void SceneTreeModel::buildNode(Node* parent, std::shared_ptr<Model> model)
{
    for (auto& mesh : model->meshes()) {
        auto child = std::make_unique<Node>(Node{Node::MeshNode, nullptr, nullptr, model, mesh, parent});
        parent->children.push_back(std::move(child));
    }
}


QModelIndex SceneTreeModel::index(int row, int column, const QModelIndex& parent) const
{
    if (!hasIndex(row, column, parent))
        return QModelIndex();

    Node* parentNode = parent.isValid() ? nodeFromIndex(parent) : m_root.get();
    if (!parentNode || row < 0 || row >= static_cast<int>(parentNode->children.size()))
        return QModelIndex();

    Node* childNode = parentNode->children[row].get();
    return createIndex(row, column, childNode);
}


QModelIndex SceneTreeModel::parent(const QModelIndex& child) const
{
    if (!child.isValid())
        return QModelIndex();

    Node* childNode = static_cast<Node*>(child.internalPointer());
    if (!childNode || !childNode->parent || childNode->parent == m_root.get())
        return QModelIndex();

    Node* parentNode = childNode->parent;
    if (parentNode == m_root.get())
        return QModelIndex();

    Node* grandParent = parentNode->parent;
    if (!grandParent)
        return QModelIndex();

    // Поиск индекса parentNode среди детей grandParent
    int row = -1;
    for (int i = 0; i < static_cast<int>(grandParent->children.size()); ++i) {
        if (grandParent->children[i].get() == parentNode) {
            row = i;
            break;
        }
    }
    if (row == -1)
        return QModelIndex();

    return createIndex(row, 0, parentNode);
}


int SceneTreeModel::rowCount(const QModelIndex& parent) const
{
    if (parent.column() > 0)
        return 0;

    Node* parentNode = parent.isValid() ? nodeFromIndex(parent) : m_root.get();
    if (!parentNode)
        return 0;

    return static_cast<int>(parentNode->children.size());
}


QVariant SceneTreeModel::data(const QModelIndex& index, int role) const
{
    if (!index.isValid())
        return QVariant();

    Node* node = nodeFromIndex(index);
    if (!node)
        return QVariant();

    if (role == Qt::DisplayRole || role == NameRole) {
        switch (node->type) {
            case Node::SceneNode: return "Scene";
            case Node::SubSceneNode: return QString("Scene %1").arg(index.row() + 1);
            case Node::ModelNode: return QString("Model %1").arg(index.row() + 1);
            case Node::MeshNode:  return QString("Mesh %1").arg(index.row() + 1);
        }
    }
    else if (role == MeshCountRole && node->type == Node::ModelNode && node->model) {
        return static_cast<int>(node->model->meshes().size());
    }
    else if (role == TransformRole && node->type == Node::ModelNode && node->model) {
        const Transform& t = node->model->transform();
        return QString("Pos: (%1, %2, %3)")
                .arg(t.matrix().column(3).x())
                .arg(t.matrix().column(3).y())
                .arg(t.matrix().column(3).z());
    }
    else if (role == Qt::CheckStateRole && node->type == Node::SubSceneNode && node->subScene) {
        return node->subScene->isVisible() ? Qt::Checked : Qt::Unchecked;
    }

    return QVariant();
}


bool SceneTreeModel::setData(const QModelIndex& index, const QVariant& value, int role)
{
    if (role != Qt::CheckStateRole)
        return false;

    Node* node = nodeFromIndex(index);
    if (!node || node->type != Node::SubSceneNode || !node->subScene)
        return false;

    bool checked = (value.toInt() == Qt::Checked);
    node->subScene->setVisible(checked);
    emit dataChanged(index, index, {role});
    return true;
}


Qt::ItemFlags SceneTreeModel::flags(const QModelIndex& index) const
{
    Qt::ItemFlags flags = QAbstractItemModel::flags(index);
    Node* node = nodeFromIndex(index);
    if (node && node->type == Node::SubSceneNode)
        flags |= Qt::ItemIsUserCheckable;
    return flags;
}


SceneTreeModel::Node* SceneTreeModel::nodeFromIndex(const QModelIndex& index) const
{
    if (!index.isValid())
        return nullptr;
    return static_cast<Node*>(index.internalPointer());
}


std::shared_ptr<void> SceneTreeModel::objectForIndex(const QModelIndex& index) const
{
    Node* node = nodeFromIndex(index);
    if (!node) return nullptr;
    switch (node->type) {
        case Node::SceneNode: return std::static_pointer_cast<void>(m_scene);
        case Node::SubSceneNode: return std::static_pointer_cast<void>(node->subScene);
        case Node::ModelNode: return std::static_pointer_cast<void>(node->model);
        case Node::MeshNode:  return std::static_pointer_cast<void>(node->mesh);
    }
    return nullptr;
}
