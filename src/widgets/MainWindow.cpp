#include "MainWindow.h"
#include "app/Application.h"
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QFile>
#include <QDebug>
#include <QVBoxLayout>
#include <QTimer>
#include <QDragEnterEvent>
#include <QDropEvent>
#include <QMimeData>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    m_glWidget = new OGLWidget(this);

    // Создаём сплиттер: дерево слева, виджет OpenGL справа
    m_splitter = new QSplitter(Qt::Horizontal, this);
    QWidget* leftPanel = new QWidget(m_splitter);
    QVBoxLayout* leftLayout = new QVBoxLayout(leftPanel);
    leftLayout->setContentsMargins(0,0,0,0);

    m_treeView = new QTreeView(leftPanel);
    m_treeModel = new SceneTreeModel(nullptr, this);
    m_treeView->setModel(m_treeModel);
    m_treeView->setHeaderHidden(true);
    leftLayout->addWidget(m_treeView);

    m_propertyWidget = new PropertyWidget(leftPanel);
    leftLayout->addWidget(m_propertyWidget);
    leftPanel->setMinimumWidth(250);

    m_splitter->addWidget(leftPanel);
    m_splitter->addWidget(m_glWidget);
    m_splitter->setStretchFactor(1, 1);
    setCentralWidget(m_splitter);

    // Панель инструментов (статусбар)
    QPushButton* loadBtn = new QPushButton("Load GLB/GLTF", this);
    connect(loadBtn, &QPushButton::clicked, this, &MainWindow::onLoadButtonClicked);

    m_controllerCombo = new QComboBox(this);
    m_controllerCombo->addItem("FPS", "fps");
    m_controllerCombo->addItem("Orbit", "orbit");
    connect(m_controllerCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &MainWindow::onControllerChanged);

    // Информационная метка
    m_infoLabel = new QLabel("FPS: 0 | Verts: 0 | Tris: 0", this);

    statusBar()->addWidget(loadBtn);
    statusBar()->addPermanentWidget(new QLabel("Camera:"));
    statusBar()->addPermanentWidget(m_controllerCombo);
    statusBar()->addPermanentWidget(m_infoLabel);

    // Подключение выбора в дереве к отображению свойств
    connect(m_treeView->selectionModel(), &QItemSelectionModel::currentChanged,
            [this](const QModelIndex& current, const QModelIndex& /*previous*/) {
                auto obj = m_treeModel->objectForIndex(current);
                m_propertyWidget->setObject(obj);
            });

    // Таймер для обновления информации о сцене (раз в секунду)
    m_infoTimer = new QTimer(this);
    connect(m_infoTimer, &QTimer::timeout, this, &MainWindow::updateSceneInfo);
    m_infoTimer->start(1000);

    // Поддержка drag-and-drop
    setAcceptDrops(true);
}

MainWindow::~MainWindow() = default;

void MainWindow::loadModelFromPath(const QString& path) {
    if (!QFile::exists(path)) {
        QMessageBox::warning(this, "Error", "File does not exist!");
        return;
    }
    statusBar()->showMessage("Loading model...");
    if (m_app) {
        connect(m_app, &Application::modelLoaded, this, &MainWindow::onModelLoaded, Qt::UniqueConnection);
        m_progressDialog = new QProgressDialog("Loading model...", "Cancel", 0, 0, this);
        m_progressDialog->setWindowModality(Qt::WindowModal);
        m_progressDialog->show();
        m_app->loadModelAsync(path);
    }
}

void MainWindow::onLoadButtonClicked() {
    QString filename = QFileDialog::getOpenFileName(this,
                                                    tr("Open 3D Model"),
                                                    "",
                                                    tr("GLB/GLTF Files (*.glb *.gltf);;All Files (*)"));
    if (filename.isEmpty())
        return;
    loadModelFromPath(filename);
}

void MainWindow::onModelLoaded(bool success, const QString& error) {
    if (m_progressDialog) {
        m_progressDialog->close();
        delete m_progressDialog;
        m_progressDialog = nullptr;
    }
    if (!success) {
        statusBar()->showMessage("Error: " + error, 5000);
        QMessageBox::warning(this, "Error", error);
    } else {
        statusBar()->showMessage("Model loaded successfully", 3000);
        if (m_app) {
            m_treeModel->setScene(m_app->scene());   // обновляем дерево
            updateSceneInfo();                       // обновляем статистику
            // Всё остальное делает Application через onSceneLoaded
        }
    }
}

void MainWindow::onControllerChanged(int index) {
    if (!m_app) return;
    if (index == 0) {
        m_app->setControllerType(ControllerType::FPS);
    } else {
        m_app->setControllerType(ControllerType::Orbit);
    }
}

void MainWindow::updateSceneInfo() {
    if (!m_app) return;
    auto scene = m_app->scene();
    if (!scene) return;
    // Получаем статистику из виджета (FPS)
    int fps = m_glWidget->fps();
    size_t verts = scene->vertexCount();
    size_t indices = scene->indexCount();
    size_t tris = indices / 3;
    m_infoLabel->setText(QString("FPS: %1 | Verts: %2 | Tris: %3")
                         .arg(fps).arg(verts).arg(tris));
}

// --- Drag-and-drop ---
void MainWindow::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasUrls()) {
        QUrl url = event->mimeData()->urls().first();
        QString path = url.toLocalFile();
        if (path.endsWith(".glb", Qt::CaseInsensitive) || path.endsWith(".gltf", Qt::CaseInsensitive))
            event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent* event) {
    QUrl url = event->mimeData()->urls().first();
    QString path = url.toLocalFile();
    if (!path.isEmpty() && m_app) {
        loadModelFromPath(path);
    }
}
