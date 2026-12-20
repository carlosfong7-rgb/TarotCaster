#include "modelselectordialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QListWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QSpinBox>
#include <QDialogButtonBox>
#include <QFormLayout>
#include <QMessageBox>
#include <QSettings>
#include <QFont>
#include<QLabel>

ModelSelectorDialog::ModelSelectorDialog(QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle(tr("Selector de modelos de IA"));
    setMinimumSize(400, 300);

    // Create widgets
    m_listWidget = new QListWidget(this);
    m_listWidget->setSelectionMode(QAbstractItemView::SingleSelection);

    QPushButton *addButton = new QPushButton(tr("Añadir"), this);
    m_editButton = new QPushButton(tr("Editar"), this);
    m_deleteButton = new QPushButton(tr("Eliminar"), this);
    m_setActiveButton = new QPushButton(tr("Establecer activo"), this);
    QPushButton *closeButton = new QPushButton(tr("Cerrar"), this);

    // Initially disable buttons that require a selection
    m_editButton->setEnabled(false);
    m_deleteButton->setEnabled(false);
    m_setActiveButton->setEnabled(false);

    // Layout
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->addWidget(m_listWidget);

    QHBoxLayout *buttonLayout = new QHBoxLayout();
    buttonLayout->addWidget(addButton);
    buttonLayout->addWidget(m_editButton);
    buttonLayout->addWidget(m_deleteButton);
    buttonLayout->addWidget(m_setActiveButton);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeButton);
    mainLayout->addLayout(buttonLayout);

    // Connect signals
    connect(addButton, &QPushButton::clicked, this, &ModelSelectorDialog::onAddClicked);
    connect(m_editButton, &QPushButton::clicked, this, &ModelSelectorDialog::onEditClicked);
    connect(m_deleteButton, &QPushButton::clicked, this, &ModelSelectorDialog::onDeleteClicked);
    connect(m_setActiveButton, &QPushButton::clicked, this, &ModelSelectorDialog::onSetActiveClicked);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);
    connect(m_listWidget, &QListWidget::itemDoubleClicked, this, &ModelSelectorDialog::onItemDoubleClicked);
    connect(m_listWidget, &QListWidget::itemSelectionChanged, this, [this]() {
        bool hasSelection = m_listWidget->currentItem() != nullptr;
        m_editButton->setEnabled(hasSelection);
        m_deleteButton->setEnabled(hasSelection);
        m_setActiveButton->setEnabled(hasSelection);
    });

    //QLabel *infoLabel = new QLabel(tr("Note: Works best with Mistral, OpenAI (ChatGPT), and Ollama (local) models."));
    //infoLabel->setToolTip("");
    QLabel *infoLabel = new QLabel(tr("Nota: Funciona con cualquier modelo de API compatible con OpenAI. Pasa el cursor para ver detalles.\\n"
                                      "DEBES reiniciar TarotCaster después de configurar tu primer modelo."));
    infoLabel->setToolTip(tr(
        "<b>✅ Totalmente compatible (formato OpenAI):</b><br>"
        "• Mistral<br>"
        "• Gemini (Google)<br>"
        "• OpenAI (ChatGPT, GPT-4)<br>"
        "• Groq (inferencia rápida, plan gratuito)<br>"
        "• Ollama (modelos locales, sin clave de API)<br>"
        "• Together AI<br>"
        "• DeepSeek<br>"
        "• Perplexity API<br>"
        "• Fireworks AI<br>"
        "• AnyLocal (modo de compatibilidad OpenAI)<br><br>"
        "<b>❌ NO compatible (formatos diferentes):</b><br>"
        "• Claude (Anthropic)<br>"

        "• Cohere<br><br>"
        "Para modelos locales: instala Ollama y usa el endpoint http://localhost:11434/v1/chat/completions"
    ));

    mainLayout->addWidget(infoLabel);
    // Load existing models
    loadModels();
    refreshModelList();
}

ModelSelectorDialog::~ModelSelectorDialog()
{
}

QVector<Model> ModelSelectorDialog::models() const
{
    return m_models;
}

QString ModelSelectorDialog::activeModel() const
{
    return m_activeModel;
}

void ModelSelectorDialog::loadModels()
{
    m_models.clear();
    QSettings settings;

    settings.beginGroup("Models");
    m_activeModel = settings.value("ActiveModel").toString();

    QStringList modelGroups = settings.childGroups();
    for (const QString &name : modelGroups) {
        settings.beginGroup(name);
        Model model;
        model.name = name;
        model.provider = settings.value("provider").toString();
        model.endpoint = settings.value("endpoint").toString();
        model.apiKey = settings.value("apiKey").toString();
        model.modelName = settings.value("modelName").toString();
        model.temperature = settings.value("temperature", 0.7).toDouble();
        model.maxTokens = settings.value("maxTokens", 4096).toInt();
        m_models.append(model);
        settings.endGroup();
    }
    settings.endGroup();
}

void ModelSelectorDialog::saveModels()
{
    QSettings settings;
    settings.remove("Models"); // clear existing

    settings.beginGroup("Models");
    settings.setValue("ActiveModel", m_activeModel);
    for (const Model &model : m_models) {
        settings.beginGroup(model.name);
        settings.setValue("provider", model.provider);
        settings.setValue("endpoint", model.endpoint);
        settings.setValue("apiKey", model.apiKey);
        settings.setValue("modelName", model.modelName);
        settings.setValue("temperature", model.temperature);
        settings.setValue("maxTokens", model.maxTokens);
        settings.endGroup();
    }
    settings.endGroup();
    settings.sync();
}

void ModelSelectorDialog::setActiveModel(const QString &name)
{
    if (m_activeModel != name) {
        m_activeModel = name;
        saveModels();
        emit activeModelChanged(name);
    }
}

bool ModelSelectorDialog::modelNameExists(const QString &name, const QString &ignoreName) const
{
    for (const Model &m : m_models) {
        if (m.name == name && m.name != ignoreName)
            return true;
    }
    return false;
}

void ModelSelectorDialog::refreshModelList()
{
    m_listWidget->clear();
    for (const Model &model : m_models) {
        QListWidgetItem *item = new QListWidgetItem(model.name);
        if (model.name == m_activeModel) {
            QFont font = item->font();
            font.setBold(true);
            item->setFont(font);
        }
        m_listWidget->addItem(item);
    }
}

void ModelSelectorDialog::onAddClicked()
{
    showEditDialog(nullptr);
}

void ModelSelectorDialog::onEditClicked()
{
    QListWidgetItem *current = m_listWidget->currentItem();
    if (!current) return;

    QString name = current->text();
    // Find the model by name
    for (int i = 0; i < m_models.size(); ++i) {
        if (m_models[i].name == name) {
            showEditDialog(&m_models[i]);
            break;
        }
    }
}

void ModelSelectorDialog::onDeleteClicked()
{
    QListWidgetItem *current = m_listWidget->currentItem();
    if (!current) return;

    QString name = current->text();
    int ret = QMessageBox::question(this, tr("Eliminar modelo"),
                                    tr("¿Estás seguro de que quieres eliminar el modelo '%1'?").arg(name),
                                    QMessageBox::Yes | QMessageBox::No);
    if (ret != QMessageBox::Yes) return;

    // Remove from vector
    for (int i = 0; i < m_models.size(); ++i) {
        if (m_models[i].name == name) {
            m_models.removeAt(i);
            break;
        }
    }

    // If the active model was deleted, clear active
    if (m_activeModel == name) {
        setActiveModel(QString());
    }

    saveModels();
    refreshModelList();
    emit modelsChanged();
}

void ModelSelectorDialog::onSetActiveClicked()
{
    QListWidgetItem *current = m_listWidget->currentItem();
    if (!current) return;

    QString name = current->text();
    setActiveModel(name);
    refreshModelList(); // to update bold
    emit modelsChanged(); // though active changed already emitted
}

void ModelSelectorDialog::onItemDoubleClicked(QListWidgetItem *item)
{
    // Treat double-click as edit
    onEditClicked();
}

void ModelSelectorDialog::showEditDialog(Model *model)
{
    QDialog dialog(this);
    dialog.setWindowTitle(model ? tr("Editar modelo") : tr("Añadir modelo"));

    QLineEdit *nameEdit = new QLineEdit(&dialog);
    nameEdit->setText("Predeterminado");
    nameEdit->setToolTip(tr("Un nombre único para identificar esta configuración de modelo"));
    QLineEdit *providerEdit = new QLineEdit(&dialog);
    providerEdit->setText("Mistral");
    providerEdit->setToolTip(tr("El proveedor de IA (por ejemplo, Mistral, OpenAI, Ollama, etc.)"));
    QLineEdit *endpointEdit = new QLineEdit(&dialog);
    endpointEdit->setText("https://api.mistral.ai/v1/chat/completions");
    endpointEdit->setToolTip(tr("La URL completa del endpoint de API para este proveedor"));
    QLineEdit *apiKeyEdit = new QLineEdit(&dialog);
    apiKeyEdit->setEchoMode(QLineEdit::Password);
    apiKeyEdit->setToolTip(tr("Clave de API para autenticación. ¡DEBE PROPORCIONARSE! (puede no ser necesaria para modelos locales como Ollama)"));
    QLineEdit *modelNameEdit = new QLineEdit(&dialog);

    modelNameEdit->setText("mistral-medium");
    modelNameEdit->setToolTip(tr("El modelo específico que se usará (por ejemplo, mistral-medium, gpt-4, llama3)"));
    QDoubleSpinBox *tempSpin = new QDoubleSpinBox(&dialog);
    tempSpin->setRange(0.0, 2.0);
    tempSpin->setSingleStep(0.1);
    tempSpin->setValue(0.7);
    tempSpin->setToolTip(tr("Controla la aleatoriedad: los valores bajos son más deterministas y los altos más creativos\\n"
                            "Mantén 0.70 para obtener los mejores resultados"));
    QSpinBox *maxTokensSpin = new QSpinBox(&dialog);
    maxTokensSpin->setRange(1, 100000);
    maxTokensSpin->setValue(4096);
    maxTokensSpin->setToolTip(tr("Número máximo de tokens en la respuesta\\n"
                                 "Mantén 4096 para Mistral"));
    // If editing, populate fields
    if (model) {
        nameEdit->setText(model->name);
        providerEdit->setText(model->provider);
        endpointEdit->setText(model->endpoint);
        apiKeyEdit->setText(model->apiKey);
        modelNameEdit->setText(model->modelName);
        tempSpin->setValue(model->temperature);
        maxTokensSpin->setValue(model->maxTokens);
    }

    QDialogButtonBox *buttonBox = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, &dialog);

    QFormLayout *form = new QFormLayout(&dialog);
    form->addRow(tr("Nombre descriptivo:"), nameEdit);
    form->addRow(tr("Proveedor:"), providerEdit);
    form->addRow(tr("URL del endpoint:"), endpointEdit);
    form->addRow(tr("Clave de API:"), apiKeyEdit);
    form->addRow(tr("Nombre del modelo:"), modelNameEdit);
    form->addRow(tr("Temperatura:"), tempSpin);
    form->addRow(tr("Tokens máximos:"), maxTokensSpin);
    form->addRow(buttonBox);

    connect(buttonBox, &QDialogButtonBox::accepted, &dialog, &QDialog::accept);
    connect(buttonBox, &QDialogButtonBox::rejected, &dialog, &QDialog::reject);

    // Validate on accept
    connect(&dialog, &QDialog::accepted, [&]() {
        QString newName = nameEdit->text().trimmed();
        QString newProvider = providerEdit->text().trimmed();
        QString newEndpoint = endpointEdit->text().trimmed();
        QString newModelName = modelNameEdit->text().trimmed();

        // Check each required field
        if (newName.isEmpty()) {
            QMessageBox::warning(&dialog, tr("Nombre descriptivo no válido"), tr("El nombre descriptivo del modelo no puede estar vacío."));
            dialog.reject();
            return;
        }

        // Check uniqueness
        if (modelNameExists(newName, model ? model->name : QString())) {
            QMessageBox::warning(&dialog, tr("Nombre descriptivo duplicado"), tr("Ya existe un modelo con este nombre descriptivo."));
            dialog.reject();
            return;
        }

        if (newProvider.isEmpty()) {
            QMessageBox::warning(&dialog, tr("Proveedor no válido"), tr("El proveedor no puede estar vacío."));
            dialog.reject();
            return;
        }

        if (newEndpoint.isEmpty()) {
            QMessageBox::warning(&dialog, tr("Endpoint no válido"), tr("La URL del endpoint no puede estar vacía."));
            dialog.reject();
            return;
        }

        if (newModelName.isEmpty()) {
            QMessageBox::warning(&dialog, tr("Nombre de modelo no válido"), tr("El nombre del modelo no puede estar vacío."));
            dialog.reject();
            return;
        }

        // Create or update model
        Model updatedModel;
        updatedModel.name = newName;
        updatedModel.provider = providerEdit->text().trimmed();
        updatedModel.endpoint = endpointEdit->text().trimmed();
        updatedModel.apiKey = apiKeyEdit->text();
        updatedModel.modelName = modelNameEdit->text().trimmed();
        updatedModel.temperature = tempSpin->value();
        updatedModel.maxTokens = maxTokensSpin->value();

        if (model) {
            // Editing: replace existing
            *model = updatedModel;
            if (model->name == m_activeModel) {
                            emit activeModelChanged(m_activeModel);
                        }
        } else {
            // Adding: append to vector
            m_models.append(updatedModel);
        }

        saveModels();
        refreshModelList();
        emit modelsChanged();
    });

    dialog.exec();
}
