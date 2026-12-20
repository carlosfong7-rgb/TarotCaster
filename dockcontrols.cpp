#include "dockcontrols.h"
#include<QThread>
#include"Globals.h"
#include<QSplitter>

QRandomGenerator DockControls::randomGen;

namespace {
QString deckDisplayName(const QString& deckName)
{
    if (deckName == "OriginalRiderWaite")
        return "Rider-Waite original";
    if (deckName == "OriginalRiderWaite (Usuario)")
        return "Rider-Waite original (Usuario)";
    return deckName;
}
}

DockControls::DockControls(TarotScene* scene, QWidget *parent)
    : QWidget{parent},
      #ifdef GENTOO_BUILD
      cardLoader("/usr/share/tarotcaster/decks/OriginalRiderWaite"),
      #else
      cardLoader(QApplication::applicationDirPath() + "/decks/OriginalRiderWaite"),
      #endif
      tarotScene(scene)
{

    generateSeed();

    QVBoxLayout* layout = new QVBoxLayout(this);
    // Create deck selector group
    QLabel* deckLabel = new QLabel("Selección de mazo", this);

    deckSelector = new QComboBox(this);

    // Load decks from cards directory
    connect(deckSelector, &QComboBox::currentTextChanged,
            this, &DockControls::onDeckSelected);

    loadAvailableDecks();
    //
    int index = findDeckIndex("OriginalRiderWaite");
    if (index >= 0) {
        deckSelector->setCurrentIndex(index);
    }
    //
    if (deckSelector->count() >= 0) {
        onDeckSelected(deckSelector->currentText());
    }
    layout->addWidget(deckLabel);
    layout->addWidget(deckSelector);
    layout->addSpacing(4);

    // Create spread selector group
    //QGroupBox* spreadGroup = new QGroupBox("Spread Type", this);
    //QVBoxLayout* spreadLayout = new QVBoxLayout(spreadGroup);
    QLabel* spreadLabel = new QLabel("Selección de tirada", this);
    spreadSelector = new QComboBox(this);
    //add custom spreads
    if (tarotScene) {
        QVector<TarotScene::CustomSpread> customSpreads = tarotScene->getCustomSpreads();
        for (const auto& spread : customSpreads) {
            spreadSelector->addItem(spread.name, "custom");
        }
    } else {
    }

    if (spreadSelector->count() > 0) {
        spreadSelector->setCurrentIndex(0);
        g_currentSpreadName = spreadSelector->currentText();
        g_isCustomSpread = true;
        g_currentSpreadType = -1;
    }

    //
    layout->addWidget(spreadLabel);
    layout->addWidget(spreadSelector);
    layout->addSpacing(4);

    // Create options group
    //QGroupBox* optionsGroup = new QGroupBox("Options", this);
    //QVBoxLayout* optionsLayout = new QVBoxLayout(optionsGroup);
    allowReversed = new QCheckBox("Permitir cartas invertidas", this);
    allowReversed->setToolTip("Al marcar esta casilla se mostrarán también las cartas invertidas");
    swapEightEleven = new QCheckBox("Intercambiar VIII y XI", this);
    swapEightEleven->setToolTip("En algunos mazos, como el de Marsella, estas dos cartas van intercambiadas.\n"
                                "Al marcar esta casilla se mostrarán los significados correctos de las cartas");
    //
    QLabel* zoomLabel = new QLabel("Nivel de zoom:", this);
    zoomSlider = new QSlider(Qt::Horizontal, this);
    zoomSlider->setRange(50, 200); // 50% to 200%
    zoomSlider->setValue(100);     // Start at 100%
    zoomSlider->setTickInterval(25);
    zoomSlider->setTickPosition(QSlider::TicksBelow);
    zoomSlider->setToolTip("Ajusta el nivel de zoom de la vista");

    //

    layout->addWidget(allowReversed);
    layout->addWidget(swapEightEleven);
    layout->addWidget(zoomLabel);
    layout->addWidget(zoomSlider);
    layout->addSpacing(4);

    // Create action buttons
    shuffleButton = new QPushButton("Barajar mazo", this);
    shuffleButton->setToolTip("Presiona este botón, concéntrate en tu pregunta y mueve el cursor del ratón para reunir el azar.\n"
                              "Este es el equivalente digital de barajar físicamente las cartas.\n"
                              "Opcionalmente, puedes primero 'Mostrar mazo completo' y mover el cursor\n"
                              "para infundir entropía a las cartas. Al terminar, 'Detener barajado' y 'Tirar cartas'");
    dealButton = new QPushButton("Tirar cartas", this);

    clearButton = new QPushButton("Limpiar cartas", this);
    clearButton->setVisible(false);

    //display full deck
    displayFullDeckButton = new QPushButton("Mostrar mazo completo", this);
    displayFullDeckButton->setVisible(false);
    layout->addWidget(displayFullDeckButton);
    layout->addWidget(clearButton);
    layout->addWidget(shuffleButton);
    layout->addWidget(dealButton);

    // Add Get Reading button
    getReadingButton = new QPushButton("Obtener lectura", this);
    layout->addWidget(getReadingButton);

    // Create the reading display area directly in the main layout
    readingDisplay = new QTextEdit(this);
    readingDisplay->setAcceptRichText(true);
    readingDisplay->setReadOnly(true);
    //readingDisplay->setStyleSheet("background-color: #1a1a1a; color: gold; border: none;");
    readingDisplay->setMinimumHeight(200);
    readingDisplay->setPlaceholderText("Tu lectura de tarot aparecerá aquí...");

    // Set the text edit to take all available space
    layout->addWidget(readingDisplay, 1); // The stretch factor of 1 makes it take all available space

    shuffleButton->setObjectName("shuffleButton");
    dealButton->setObjectName("dealButton");
    clearButton->setObjectName("clearButton");
    displayFullDeckButton->setObjectName("displayFullDeckButton");
    getReadingButton->setObjectName("readingButton");
    readingDisplay->setObjectName("readingDisplay");

    // Connect all signals

    connect(allowReversed, &QCheckBox::toggled,
            this, &DockControls::reversedCardsToggled);
    connect(swapEightEleven, &QCheckBox::toggled,
            this, &DockControls::swapEightElevenToggled);


    //connect(spreadSelector, &QComboBox::currentTextChanged,
      //      this, &DockControls::spreadTypeChanged);

    connect(spreadSelector, &QComboBox::currentTextChanged, this, [this](const QString& spreadName) {
        // Update globals
        g_currentSpreadName = spreadName;
        g_isCustomSpread = (spreadSelector->currentData().toString() == "custom");

        if (!g_isCustomSpread) {
            if (spreadName == "Una carta") {
                g_currentSpreadType = 1;
            } else if (spreadName == "Tres cartas") {
                g_currentSpreadType = 2;
            } else if (spreadName == "Cruz celta") {
                g_currentSpreadType = 4;
            } else if (spreadName == "Herradura") {
                g_currentSpreadType = 3;
            } else if (spreadName == "Rueda zodiacal") {
                g_currentSpreadType = 5;
            }
        } else {
            g_currentSpreadType = -1;
        }

        // Emit signal with the spread name
        emit spreadTypeChanged(spreadName);
    });

    connect(dealButton, &QPushButton::clicked, this, &DockControls::onDealClicked);

    // Connect the Get Reading button
    connect(getReadingButton, &QPushButton::clicked, this, &DockControls::getReadingRequested);

    //shuffle
    mouseTimer = new QTimer(this);
    mouseTimer->setInterval(50);
    connect(mouseTimer, &QTimer::timeout, this, &DockControls::collectMouseData);
    connect(shuffleButton, &QPushButton::clicked, this, &DockControls::toggleShuffle);

    //full deck
    connect(displayFullDeckButton, &QPushButton::clicked, this, &DockControls::onDisplayFullDeckClicked);
}


DockControls::~DockControls()
{
    // Stop the timer if it's running
    if (mouseTimer && mouseTimer->isActive()) {
        mouseTimer->stop();
    }

    // Restore cursor if we're in shuffling mode
    if (isShuffling) {
        QApplication::restoreOverrideCursor();
    }

    // Qt will handle deleting all child widgets automatically
}


void DockControls::toggleShuffle() {
    if (!isShuffling) {
        // Start shuffling
        entropyData.clear();
        mouseTimer->start();
        shuffleButton->setText("Detener barajado");
        isShuffling = true;

        // Change cursor to crosshair (+)
        QApplication::setOverrideCursor(Qt::CrossCursor);

    } else {
        // Stop shuffling
        mouseTimer->stop();
        generateSeed();
        shuffleButton->setText("Barajar mazo");
        isShuffling = false;

        // Restore default cursor
        QApplication::restoreOverrideCursor();
    }
}

void DockControls::collectMouseData() {
    QPoint mousePos = QCursor::pos();
    qint64 entropy = mousePos.x() * mousePos.y() + QDateTime::currentMSecsSinceEpoch();
    entropyData.append(entropy);
}

void DockControls::generateSeed() {
    // Start with current time in milliseconds for basic randomness
    qint64 seed = QDateTime::currentMSecsSinceEpoch();

    // Add process ID and thread ID for additional uniqueness
    seed ^= (qint64)QCoreApplication::applicationPid();
    seed ^= (qint64)QThread::currentThreadId();

    // Add a truly random value from Qt's secure random generator
    QRandomGenerator secureRandom = QRandomGenerator::securelySeeded();
    seed ^= secureRandom.generate64();

    // Add mouse entropy data if available (from shuffling)
    for (const qint64& value : entropyData) {
        seed ^= value;
    }

    // Seed our main random generator
    randomGen.seed(seed);
}


void DockControls::onDisplayFullDeckClicked() {
    emit displayFullDeckRequested();
}




void DockControls::onDealClicked() {
    emit dealRequested();
}

void DockControls::loadAvailableDecks() {
    deckSelector->clear();

    // System decks location (application directory)
#ifdef GENTOO_BUILD
    QString systemDecksPath = "/usr/share/tarotcaster/decks";
#else
    QString systemDecksPath = QCoreApplication::applicationDirPath() + "/decks";
#endif

    // User decks location - use the application name from QCoreApplication
    QString appName = QCoreApplication::applicationName();
    if (appName.isEmpty()) {
        appName = "TarotCaster"; // Fallback if app name isn't set
    }

    //QString userDecksPath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/decks";
    //QString unorderedDecksPath = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation) + "/unordered_decks";


    // Create user decks directory if it doesn't exist
    QDir userDecksDir(getUserDecksDirPath());
    if (!userDecksDir.exists()) {
        bool created = userDecksDir.mkpath(".");
    }
    // create unordered decks dir
    QDir unorderedDecksDir(getUnorderedDecksDirPath());
    if (!unorderedDecksDir.exists()) {
        bool created = unorderedDecksDir.mkpath(".");
    }
    // Load system decks
    QDir systemDecksDir(systemDecksPath);
    QStringList systemDeckDirs = systemDecksDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    // Load user decks
    QStringList userDeckDirs = userDecksDir.entryList(QDir::Dirs | QDir::NoDotAndDotDot);

    // Add system decks to selector
    foreach (const QString &deckName, systemDeckDirs) {
        deckSelector->addItem(deckDisplayName(deckName), systemDecksPath + "/" + deckName);
    }

    // Add user decks to selector
    foreach (const QString &deckName, userDeckDirs) {
        // Check if this deck name already exists in system decks
        if (systemDeckDirs.contains(deckName)) {
            deckSelector->addItem(deckDisplayName(deckName) + " (Usuario)", getUserDecksDirPath() + "/" + deckName);
        } else {
            deckSelector->addItem(deckDisplayName(deckName), getUserDecksDirPath() + "/" + deckName);
        }
    }

    if (deckSelector->count() > 0) {
        deckSelector->setCurrentIndex(0);
    }
}

QSlider *DockControls::getZoomSlider() const
{
    return zoomSlider;
}




int DockControls::findDeckIndex(const QString& deckName) const
{
    int index = deckSelector->findText(deckName);
    if (index != -1)
        return index;
    return deckSelector->findText(deckDisplayName(deckName));
}

void DockControls::onDeckSelected(const QString& deckName) {

    g_currentDeckName = deckName;
    // Get the full path from the item data

    int index = deckSelector->currentIndex();
    QString deckPath = deckSelector->itemData(index).toString();

    g_currentDeckPath = deckPath;  // Also store path in global

    // If the path is empty (for backward compatibility), use the old method
    if (deckPath.isEmpty()) {
#ifdef GENTOO_BUILD
        deckPath = "/usr/share/tarotcaster/decks/" + deckName;

#else
        deckPath = QApplication::applicationDirPath() + "/decks/" + deckName;
#endif
    }


    //cardLoader = new CardLoader(deckPath);
    cardLoader = CardLoader(deckPath);

    emit deckLoaded(&cardLoader);
}

