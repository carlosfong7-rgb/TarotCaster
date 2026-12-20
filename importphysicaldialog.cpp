// importphysicaldialog.cpp
#include "importphysicaldialog.h"
#include "Globals.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QListWidget>
#include <QCheckBox>
#include <QPushButton>
#include <QFileDialog>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QDateTime>
#include <QMessageBox>
#include <QStandardPaths>
#include <QDir>
#include <QFile>
#include"journalmanager.h"

ImportPhysicalDialog::ImportPhysicalDialog(QWidget *parent)
    : QDialog(parent)
    , m_spreadType(0)
    , m_cardListWidget(nullptr)
    , m_positionListWidget(nullptr)
    , m_reversedCheckBox(nullptr)
    , m_assignButton(nullptr)
    , m_saveButton(nullptr)
    , m_cancelButton(nullptr)
    , m_selectedPositionLabel(nullptr)
    , m_currentSelectedPosition(-1)
{
    
    setupUI();
    populateCardList();
    loadSpreadPositions();
}

ImportPhysicalDialog::~ImportPhysicalDialog()
{
}

void ImportPhysicalDialog::setupUI()
{
    setWindowTitle("Importar cartas físicas");
    setMinimumSize(800, 500);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(this);
    
    QHBoxLayout* contentLayout = new QHBoxLayout();
    
    // Left side - Card list (00-77)
    QVBoxLayout* leftLayout = new QVBoxLayout();
    QLabel* cardListLabel = new QLabel("Cartas disponibles (00-77):", this);
    leftLayout->addWidget(cardListLabel);
    m_cardListWidget = new QListWidget(this);
    leftLayout->addWidget(m_cardListWidget);
    contentLayout->addLayout(leftLayout, 1);
    
    // Center - Assignment controls
    QVBoxLayout* centerLayout = new QVBoxLayout();
    QLabel* arrowLabel = new QLabel("→", this);
    arrowLabel->setAlignment(Qt::AlignCenter);
    arrowLabel->setStyleSheet("font-size: 24px; font-weight: bold;");
    centerLayout->addWidget(arrowLabel);
    
    m_assignButton = new QPushButton("Asignar carta a la posición", this);
    m_assignButton->setEnabled(false);
    centerLayout->addWidget(m_assignButton);
    
    m_reversedCheckBox = new QCheckBox("Invertida", this);
    m_reversedCheckBox->setEnabled(false);
    centerLayout->addWidget(m_reversedCheckBox);
    
    centerLayout->addStretch();
    contentLayout->addLayout(centerLayout);
    
    // Right side - Position list
    QVBoxLayout* rightLayout = new QVBoxLayout();
    QLabel* positionListLabel = new QLabel("Posiciones de la tirada:", this);
    rightLayout->addWidget(positionListLabel);
    m_positionListWidget = new QListWidget(this);
    rightLayout->addWidget(m_positionListWidget);
    m_selectedPositionLabel = new QLabel("Ninguna posición seleccionada", this);
    rightLayout->addWidget(m_selectedPositionLabel);
    contentLayout->addLayout(rightLayout, 1);
    
    mainLayout->addLayout(contentLayout);
    
    // Bottom buttons
    QHBoxLayout* buttonLayout = new QHBoxLayout();
    QLabel *instructionsLabel = new QLabel(this);
    QString instructions = "Nota: Abrí este diálogo solo después de seleccioner el mazo y la tirada deseados.";
    instructionsLabel->setText(instructions);
    buttonLayout->addStretch();

    buttonLayout->addWidget(instructionsLabel);
    buttonLayout->addStretch();
    m_saveButton = new QPushButton("Guardar", this);
    m_cancelButton = new QPushButton("Cancelar", this);
    buttonLayout->addWidget(m_saveButton);
    buttonLayout->addWidget(m_cancelButton);
    mainLayout->addLayout(buttonLayout);
    
    // Connections
    connect(m_cardListWidget, &QListWidget::itemSelectionChanged, [this]() {
        bool hasCardSelected = m_cardListWidget->currentItem() != nullptr;
        m_assignButton->setEnabled(hasCardSelected && m_currentSelectedPosition >= 0);
    });
    
    connect(m_positionListWidget, &QListWidget::itemSelectionChanged, [this]() {
        int row = m_positionListWidget->currentRow();
        if (row >= 0 && row < m_positionNames.size()) {
            m_currentSelectedPosition = row;
            m_selectedPositionLabel->setText(QString("Seleccionado: %1").arg(m_positionNames[row]));
            m_reversedCheckBox->setEnabled(true);
            
            // Check if this position already has a card assigned
            for (const auto& card : m_assignedCards) {
                if (card.position == row) {
                    int cardNumber = card.number;
                    for (int i = 0; i < m_cardListWidget->count(); i++) {
                        QListWidgetItem* item = m_cardListWidget->item(i);
                        if (item->data(Qt::UserRole).toInt() == cardNumber) {
                            m_cardListWidget->setCurrentItem(item);
                            m_reversedCheckBox->setChecked(card.reversed);
                            break;
                        }
                    }
                    break;
                }
            }
            
            bool hasCardSelected = m_cardListWidget->currentItem() != nullptr;
            m_assignButton->setEnabled(hasCardSelected);
        } else {
            m_currentSelectedPosition = -1;
            m_selectedPositionLabel->setText("Ninguna posición seleccionada");
            m_reversedCheckBox->setEnabled(false);
            m_assignButton->setEnabled(false);
        }
    });
    
    connect(m_assignButton, &QPushButton::clicked, this, &ImportPhysicalDialog::onAssignClicked);
    connect(m_saveButton, &QPushButton::clicked, this, &ImportPhysicalDialog::onSaveClicked);
    connect(m_cancelButton, &QPushButton::clicked, this, &QDialog::reject);
}

void ImportPhysicalDialog::populateCardList()
{
    for (int i = 0; i <= 77; i++) {
        QString key = QString("%1").arg(i, 2, 10, QChar('0'));
        QString cardName = tarotNames.value(key, "Carta desconocida");
        QString displayText = QString("%1: %2").arg(key).arg(cardName);
        QListWidgetItem* item = new QListWidgetItem(displayText);
        item->setData(Qt::UserRole, i);
        m_cardListWidget->addItem(item);
    }
}

void ImportPhysicalDialog::loadSpreadPositions()
{
    // Read from globals
    QString spreadName = g_currentSpreadName;
    bool isCustom = g_isCustomSpread;
    m_deckName = g_currentDeckName;
    

    // DEBUG: Print what we got from globals

    // Default spreads and their positions
    if (!isCustom) {
        if (spreadName == "Una carta") {
            m_positionNames = {"La carta"};
            m_spreadType = 1; // SingleCard
        }
        else if (spreadName == "Tres cartas") {
            m_positionNames = {"Pasado", "Presente", "Futuro"};
            m_spreadType = 2; // ThreeCard
        }
        else if (spreadName == "Cruz celta") {
            m_positionNames = {
                "Presente (centro de la cruz)",
                "Desafío (cruza el presente)",
                "Base (debajo)",
                "Pasado (izquierda)",
                "Corona (arriba)",
                "Futuro (derecha)",
                "Tú mismo (parte inferior del bastón)",
                "Entorno (segundo desde abajo)",
                "Esperanzas/Miedos (tercero desde abajo)",
                "Resultado (parte superior del bastón)"
            };
            m_spreadType = 4; // CelticCross
        }
        else if (spreadName == "Herradura") {
            m_positionNames = {
                "Pasado",
                "Presente",
                "Influencias ocultas",
                "Obstáculos",
                "Influencias externas",
                "Consejo",
                "Resultado"
            };
            m_spreadType = 3; // Horseshoe
        }
        else if (spreadName == "Rueda zodiacal") {
            m_positionNames = {
                "Aries (casa 1): yo, identidad, apariencia, comienzos",
                "Tauro (casa 2): posesiones, valores, recursos, autoestima",
                "Géminis (casa 3): comunicación, hermanos, viajes locales, aprendizaje",
                "Cáncer (casa 4): hogar, familia, raíces, base emocional",
                "Leo (casa 5): creatividad, romance, hijos, placer",
                "Virgo (casa 6): salud, rutina diaria, servicio, trabajo",
                "Libra (casa 7): asociaciones, matrimonio, enemigos abiertos, contratos",
                "Escorpio (casa 8): transformación, recursos compartidos, intimidad, muerte/renacimiento",
                "Sagitario (casa 9): educación superior, filosofía, viajes, expansión",
                "Capricornio (casa 10): carrera, imagen pública, autoridad, logro",
                "Acuario (casa 11): amigos, grupos, esperanzas, causas humanitarias",
                "Piscis (casa 12): inconsciente, secretos, espiritualidad, autosabotaje"
            };
            m_spreadType = 5; // ZodiacSpread
        }
        else {
            // Unknown default spread
            showErrorMessage(QString("Tirada desconocida: '%1'").arg(spreadName));
            reject();
            return;
        }
    }
    else {
        // Custom spread - read from custom_spreads.json
        QString jsonPath = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation) + "/custom_spreads.json";
        
        QFile file(jsonPath);
        if (!file.open(QIODevice::ReadOnly)) {
            showErrorMessage(QString("No se pudo abrir custom_spreads.json: archivo no encontrado.\nRuta: %1").arg(jsonPath));
            reject();
            return;
        }
        
        QByteArray data = file.readAll();
        file.close();
        
        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!doc.isArray()) {
            showErrorMessage("custom_spreads.json está dañado (no es un arreglo)");
            reject();
            return;
        }
        
        QJsonArray spreadsArray = doc.array();
        bool found = false;
        
        for (const QJsonValue& value : spreadsArray) {
            QJsonObject spreadObj = value.toObject();
            QString name = spreadObj["name"].toString();
            
            if (name == spreadName) {
                // Found the custom spread
                QJsonArray positionsArray = spreadObj["positions"].toArray();
                


                // Extract just the names in order
                m_positionNames.clear();
                for (const QJsonValue& posValue : positionsArray) {
                              QJsonObject posObj = posValue.toObject();
                              QString posName = posObj["name"].toString();
                              m_positionNames.append(posName);
                          }
                
                m_spreadType = 6; // Custom spread has no fixed type ID
                found = true;
                break;
            }
        }
        
        if (!found) {
            showErrorMessage(QString("No se encontró la tirada personalizada: '%1' en custom_spreads.json").arg(spreadName));
            reject();
            return;
        }
    }
    
    // Initialize assigned cards array
    m_assignedCards.clear();
    for (int i = 0; i < m_positionNames.size(); i++) {
        AssignedCard card;
        card.number = -1;
        card.position = i;
        card.reversed = false;
        m_assignedCards.append(card);
    }
    
    updatePositionList();
}

void ImportPhysicalDialog::updatePositionList()
{
    if (!m_positionListWidget) return;
    
    m_positionListWidget->clear();
    
    for (int i = 0; i < m_positionNames.size(); i++) {
        QString displayText = QString("Posición %1: %2").arg(i).arg(m_positionNames[i]);
        
        // Check if card is assigned
        for (const auto& card : m_assignedCards) {
            if (card.position == i && card.number >= 0) {
                QString cardName = getCardName(card.number);
                QString reversedText = card.reversed ? " (Invertida)" : " (Derecha)";
                displayText += QString("\n   → Carta %1: %2%3")
                               .arg(card.number, 2, 10, QChar('0'))
                               .arg(cardName)
                               .arg(reversedText);
                break;
            }
        }
        
        m_positionListWidget->addItem(displayText);
    }
}

void ImportPhysicalDialog::onAssignClicked()
{
    if (m_currentSelectedPosition < 0 || m_currentSelectedPosition >= m_positionNames.size()) {
        return;
    }
    
    QListWidgetItem* cardItem = m_cardListWidget->currentItem();
    if (!cardItem) {
        return;
    }
    
    int cardNumber = cardItem->data(Qt::UserRole).toInt();
    bool reversed = m_reversedCheckBox->isChecked();
    

    for (const auto& card : m_assignedCards) {
        if (card.number == cardNumber && card.position != m_currentSelectedPosition) {
            QMessageBox::warning(this, "Carta duplicada",
                QString("La carta %1 ya está asignada a la posición %2.\nEliminala primero o elige otra carta.")
                .arg(cardNumber).arg(card.position));
            return;
        }
    }

    // Update or add assignment
    bool found = false;
    for (int i = 0; i < m_assignedCards.size(); i++) {
        if (m_assignedCards[i].position == m_currentSelectedPosition) {
            m_assignedCards[i].number = cardNumber;
            m_assignedCards[i].reversed = reversed;
            found = true;
            break;
        }
    }
    
    if (!found) {
        AssignedCard newCard;
        newCard.number = cardNumber;
        newCard.position = m_currentSelectedPosition;
        newCard.reversed = reversed;
        m_assignedCards.append(newCard);
    }
    
    updatePositionList();
}

void ImportPhysicalDialog::onSaveClicked()
{
    // Check if all positions have cards assigned
    for (int i = 0; i < m_positionNames.size(); i++) {
        bool found = false;
        for (const auto& card : m_assignedCards) {
            if (card.position == i && card.number >= 0) {
                found = true;
                break;
            }
        }
        if (!found) {
            QMessageBox::warning(this, "Incompleto",
                QString("La posición %1 no tiene ninguna carta asignada. Asigná una carta a todas las posiciones antes de guardar.")
                .arg(i));
            return;
        }
    }
    
    // Build JSON
    QJsonObject json = buildJson();
    
    // Open save dialog
    QString saveDir = getLocalDataDirPath();
    //QString saveDir =  QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);

    QDir dir;
    if (!dir.exists(saveDir)) {
        dir.mkpath(saveDir);
    }
    
    QString fileName = QFileDialog::getSaveFileName(this, 
        "Guardar lectura de tarot",
        saveDir + "/imported_spread.tarot",
        "Archivos de tarot (*.tarot)");
    
    if (fileName.isEmpty()) {
        return;
    }
    
    if (!fileName.endsWith(".tarot", Qt::CaseInsensitive)) {
        fileName += ".tarot";
    }
    
    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly)) {
        QMessageBox::critical(this, "Error", "No se pudo guardar el archivo: " + file.errorString());
        return;
    }
    
    QJsonDocument doc(json);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.close();


    // ========== ADD JOURNAL ENTRY ==========
        // Get spread type as string
        QString spreadTypeStr;
        if (g_isCustomSpread) {
            spreadTypeStr = g_currentSpreadName;  // Custom spread name
        } else {
            // Default spread names
            if (g_currentSpreadName == "Una carta") {
                spreadTypeStr = "Una carta";
            } else if (g_currentSpreadName == "Tres cartas") {
                spreadTypeStr = "Tres cartas";
            } else if (g_currentSpreadName == "Cruz celta") {
                spreadTypeStr = "Cruz celta";
            } else if (g_currentSpreadName == "Herradura") {
                spreadTypeStr = "Tirada de herradura";
            } else if (g_currentSpreadName == "Rueda zodiacal") {
                spreadTypeStr = "Tirada zodiacal";
            } else {
                spreadTypeStr = "Desconocida";
            }
        }

        // Deck name
        QString deckName = m_deckName;

        // Add entry to journal (empty notes, just the reading)
        JournalManager::instance().addEntry(spreadTypeStr, deckName, fileName, "Tirada física importada");
        // =====================================
    
    QMessageBox::information(this, "Éxito", "Lectura guardada correctamente.");
    accept();
}

QJsonObject ImportPhysicalDialog::buildJson() const
{
    QJsonObject root;
    
    // Cards array
    QJsonArray cardsArray;
    for (const auto& card : m_assignedCards) {
        if (card.number >= 0) {
            QJsonObject cardObj;
            cardObj["number"] = card.number;
            cardObj["position"] = card.position;
            cardObj["reversed"] = card.reversed;
            cardsArray.append(cardObj);
        }
    }
    root["cards"] = cardsArray;
    
    // Deck name (from globals)
    root["deckName"] = m_deckName.isEmpty() ? "Unknown" : m_deckName;
    
    // Query and reading (empty strings as requested)
    root["query"] = "";
    root["reading"] = "";
    
    // Spread type
    root["spreadType"] = m_spreadType;
    // For custom spreads, save the custom spread name
    if (g_isCustomSpread) {
        root["customSpreadName"] = g_currentSpreadName;
    }

    // Timestamp
    root["timestamp"] = getCurrentTimestamp();
    
    // Version
    root["version"] = "1.0";
    
    return root;
}

QString ImportPhysicalDialog::getCurrentTimestamp() const
{
    return QDateTime::currentDateTime().toString("yyyy-MM-ddThh:mm:ss");
}

QString ImportPhysicalDialog::getCardName(int number) const
{
    QString key = QString("%1").arg(number, 2, 10, QChar('0'));
    return tarotNames.value(key, "Carta desconocida");
}

void ImportPhysicalDialog::showErrorMessage(const QString& message)
{
    QMessageBox::critical(this, "Error", message);
}
