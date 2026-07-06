/**
 * @file SceneTreeModel.h
 * @brief Модель дерева сцены для QTreeView.
 */

#ifndef UI_SCENETREEMODEL_H
#define UI_SCENETREEMODEL_H

#include <QAbstractItemModel>
#include <memory>
#include <vector>
#include "scene/Scene.h"

class SceneTreeModel : public QAbstractItemModel {
    Q_OBJECT
public:
    enum Roles {
        NameRole = Qt::UserRole + 1,
        TransformRole,
        MeshCountRole
    };

    explicit SceneTreeModel(std::shared_ptr<Scene> scene, QObject* parent = nullptr);
    ~SceneTreeModel();

    void setScene(std::shared_ptr<Scene> scene);

    QModelIndex index(int row, int column, const QModelIndex& parent = QModelIndex()) const override;
    QModelIndex parent(const QModelIndex& child) const override;
    int rowCount(const QModelIndex& parent = QModelIndex()) const override;
    int columnCount(const QModelIndex& parent = QModelIndex()) const override { return 1; }
    QVariant data(const QModelIndex& index, int role = Qt::DisplayRole) const override;
    bool setData(const QModelIndex& index, const QVariant& value, int role = Qt::EditRole) override;
    Qt::ItemFlags flags(const QModelIndex& index) const override;

    std::shared_ptr<void> objectForIndex(const QModelIndex& index) const;

private:
    struct Node {
        enum Type { SceneNode, SubSceneNode, ModelNode, MeshNode };
        Type type;
        std::shared_ptr<Scene> scene;
        std::shared_ptr<Scene> subScene;
        std::shared_ptr<Model> model;
        std::shared_ptr<Mesh> mesh;
        Node* parent = nullptr;
        std::vector<std::unique_ptr<Node>> children;

        // Запрещаем копирование, разрешаем перемещение
        Node(const Node&) = delete;
        Node& operator=(const Node&) = delete;
        Node(Node&&) = default;
        Node& operator=(Node&&) = default;

        // Конструктор для удобства
        Node(Type t, std::shared_ptr<Scene> s, std::shared_ptr<Scene> sub,
             std::shared_ptr<Model> m, std::shared_ptr<Mesh> me, Node* p)
            : type(t), scene(s), subScene(sub), model(m), mesh(me), parent(p) {}

        ~Node() = default;
    };

    std::unique_ptr<Node> m_root;
    std::shared_ptr<Scene> m_scene;

    void rebuildTree();
    void buildNode(Node* parent, std::shared_ptr<Scene> scene);
    void buildNode(Node* parent, std::shared_ptr<Scene> subScene, bool isSubScene);
    void buildNode(Node* parent, std::shared_ptr<Model> model);
    void buildNode(Node* parent, std::shared_ptr<Mesh> mesh);
    Node* nodeFromIndex(const QModelIndex& index) const;
};

#endif // UI_SCENETREEMODEL_H
