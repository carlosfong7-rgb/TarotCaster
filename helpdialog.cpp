#include "helpdialog.h"

#include <QApplication>
#include <QStyle>
#include <QScreen>
#include"Globals.h"

HelpDialog::HelpDialog(DialogType type, QWidget *parent)
    : QDialog(parent),
    currentType(type)
{
    // Set up the dialog
    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
    resize(600, 500);

    // Center the dialog on the screen
    setGeometry(
        QStyle::alignedRect(
            Qt::LeftToRight,
            Qt::AlignCenter,
            size(),
            QGuiApplication::primaryScreen()->availableGeometry()
            )
        );

    // Create layout
    mainLayout = new QVBoxLayout(this);

    // Create title label
    titleLabel = new QLabel(this);
    titleLabel->setAlignment(Qt::AlignCenter);
    QFont titleFont = titleLabel->font();
    titleFont.setPointSize(14);
    titleFont.setBold(true);
    titleLabel->setFont(titleFont);

    // Create content browser
    contentBrowser = new QTextBrowser(this);
    contentBrowser->setOpenExternalLinks(true);
    contentBrowser->document()->setDefaultStyleSheet(
        "a { color: #d4af37; text-decoration: underline; }"
        "a:hover { color: #ffd700; }"
        );
    // Create close button
    closeButton = new QPushButton("Cerrar", this);
    connect(closeButton, &QPushButton::clicked, this, &QDialog::accept);

    // Add widgets to layout
    mainLayout->addWidget(titleLabel);
    mainLayout->addWidget(contentBrowser, 1);
    mainLayout->addWidget(closeButton);

    // Set up content based on dialog type
    switch (type) {
    case About:
        setupAbout();
        break;
    case Instructions:
        setupInstructions();
        break;
    case Spreads:
        setupSpreads();
        break;
    case AddDecks:
        setupDecks();
        break;
    case CustomSpreads :
        setupCustomSpreads();
        break;
    case CustomSpreadHelp:
        setupCustomSpreadHelp();
        break;
    case ChangeLogHelp:
        setupChangelogHelp();
        break;
    }
}

void HelpDialog::setupAbout()
{
    setWindowTitle("Acerca de TarotCaster");
    titleLabel->setText("Acerca de TarotCaster");

    QString aboutText = QString(R"(
    <h2 align="center">🎴 TarotCaster v%1</h2>
    <p align="center">Una aplicación moderna de lectura de tarot con interpretación de IA</p>
    <p align="center"><strong style="color: #27ae60;">✓ Gratis para Linux en Flathub</strong></p>
    <hr>
    <p>TarotCaster es una aplicación de código abierto que combina la lectura tradicional de tarot con
    capacidades de interpretación mediante IA.</p>
    <p>Funciones:</p>
    <ul>
        <li>Variedad de mazos de tarot (Rider-Waite, Marseille, Visconti, Sola Busca)</li>
        <li>Diferentes disposiciones de tiradas (Tirada de una carta, Tirada de tres cartas, Cruz celta, Herradura, Rueda zodiacal y personalizadas)</li>
        <li>Interpretaciones de lecturas con IA (Mistral, OpenAI, Groq, Ollama)</li>
        <li>Guardar y cargar lecturas en formato JSON</li>
        <li>Diseñador de tiradas personalizadas con arrastrar y soltar</li>
        <li>Sistema de diario para seguir y registrar lecturas</li>
        <li>Ver tiradas con diferentes mazos</li>
    </ul>
    <p>Desarrollado con Qt 6 y C++.</p>

    <p><strong>Binarios para Windows y macOS:</strong><br>
    <a href="https://jnanadhakini.gumroad.com/">→ https://jnanadhakini.gumroad.com/</a></p>

    <p><strong>Código fuente y versión para Linux:</strong><br>
    <a href="https://github.com/alamahant/TarotCaster">→ https://github.com/alamahant/TarotCaster</a></p>

    <hr>
    <p align="center" style="color: gray; font-size: 12px;">© 2025 Alamahant — Licencia GPL-3.0</p>
)").arg(QApplication::applicationVersion());

    contentBrowser->setHtml(aboutText);
}


void HelpDialog::setupInstructions()
{
    setWindowTitle("Instrucciones de TarotCaster");
    titleLabel->setText("Cómo usar TarotCaster");

    QString instructionsText = R"(
        <h2 align="center">Primeros pasos con TarotCaster</h2>
        <hr>
        <h3>Uso básico</h3>
        <ol>
            <li><strong>Seleccionar un mazo</strong> - Elegir entre los mazos de tarot disponibles en el menú desplegable.</li>
            <li><strong>Elegir una tirada</strong> - Seleccionar el tipo de lectura que quieres realizar.</li>
            <li><strong>Barajar</strong> - Haz clic en el botón Barajar para aleatorizar las cartas.</li>
            <li><strong>Tirar cartas</strong> - Haz clic en Tirar cartas para disponer la tirada.</li>
            <li><strong>Obtener lectura</strong> - Haz clic en Obtener lectura para recibir una interpretación de la IA.</li>
        </ol>

        <h3>Barajado interactivo</h3>
        <p>El sistema de barajado único de TarotCaster crea una conexión personal con tu lectura:</p>
        <ol>
            <li>Cuando presionas "Barajar", el cursor cambia a una mira</li>
            <li>Mueve el cursor por la pantalla para reunir entropía e infundir tu energía</li>
            <li>Este movimiento crea un patrón de barajado único según tu interacción personal</li>
            <li>Cuando estés listo, presiona "Detener barajado" para completar el proceso</li>
            <li>Después, haz clic en "Tirar cartas" para disponer la tirada</li>
        </ol>
        <p>Este enfoque interactivo crea una conexión más fuerte entre tú y tu lectura,
        similar a barajar físicamente un mazo de cartas.</p>

        <h3>Importar tirada física (menú Herramientas)</h3>
        <ol>
            <li><strong>Prepara tu tirada física</strong>
                <ul>
                    <li>Coloca tus cartas de tarot físicas en la posición deseada de la tirada</li>
                    <li>Anota qué carta (00-77) va en cada posición</li>
                    <li>Anota si cada carta está derecha o invertida</li>
                </ul>
            </li>
            <li><strong>Abrir el diálogo de importación</strong>
                <ul>
                    <li>Desde la barra de menú principal, entra en <strong>Herramientas → Importar tirada física</strong></li>
                    <li>Asegúrate de haber seleccionado el mazo y la tirada de destino desde la ventana principal antes de abrir este diálogo</li>
                </ul>
            </li>
            <li><strong>Asignar cartas a posiciones</strong>
                <ul>
                    <li><strong>Panel izquierdo (Cartas disponibles):</strong> Selecciona una carta de la lista (00-77 con nombres de cartas)</li>
                    <li><strong>Panel derecho (Posiciones de la tirada):</strong> Haz clic en una posición para seleccionarla</li>
                    <li>Marca <strong>"Invertida"</strong> si la carta física está invertida</li>
                    <li>Haz clic en <strong>"Asignar carta a la posición"</strong> para asignar la carta seleccionada a la posición elegida</li>
                </ul>
            </li>
            <li><strong>Verificar asignaciones</strong>
                <ul>
                    <li>El panel derecho se actualiza para mostrar qué carta está asignada a cada posición</li>
                    <li>No puedes asignar el mismo número de carta a varias posiciones</li>
                </ul>
            </li>
            <li><strong>Completar todas las posiciones</strong>
                <ul>
                    <li>Cada posición de la tirada debe tener una carta asignada</li>
                    <li>El botón "Guardar" te avisará si alguna posición está incompleta</li>
                </ul>
            </li>
            <li><strong>Guardar la lectura importada</strong>
                <ul>
                    <li>Haz clic en <strong>"Guardar"</strong> al final del diálogo</li>
                    <li>Elige una ubicación y un nombre de archivo (usa por defecto la extensión .tarot)</li>
                    <li>La lectura se guarda como un archivo .tarot estándar</li>
                </ul>
            </li>
            <li><strong>Entrada en el diario</strong>
                <ul>
                    <li>Se crea automáticamente una entrada en el Diario para esta lectura importada</li>
                    <li>La entrada incluye el tipo de tirada, el nombre del mazo y la ruta del archivo</li>
                </ul>
            </li>
        </ol>

        <h3>Interpretación con IA</h3>
        <p>TarotCaster usa modelos de lenguaje de Mistral AI para ofrecer interpretaciones de tarot.
        Para usar esta función con Mistral, necesitas una clave de API gratuita:</p>
        <ol>
            <li>Visita <a href="https://console.mistral.ai/">https://console.mistral.ai/</a> para crear una cuenta gratuita</li>
            <li>Genera una clave de API en tu panel de Mistral AI</li>
            <li>Introduce la clave en TarotCaster desde Ajustes → Configurar modelos de IA...</li>
        </ol>
        <p>El plan gratuito ofrece acceso suficiente para lecturas de tarot personales.</p>

        <h3>Opciones</h3>
        <ul>
            <li><strong>Permitir cartas invertidas</strong> - Al marcar esta opción, las cartas pueden aparecer boca abajo, agregando significados adicionales.</li>
            <li><strong>Guardar/cargar</strong> - Usa el menú Archivo para guardar lecturas y consultarlas después.</li>
            <li><strong>Clave de API</strong> - Configura tu clave de Mistral AI en Ajustes → Configurar modelos de IA para habilitar las interpretaciones.</li>
        </ul>

        <h3>Consejos para mejores lecturas</h3>
        <ul>
            <li>Concéntrate en una pregunta o situación específica antes de barajar.</li>
            <li>Dedica tiempo a reflexionar sobre cada carta antes de solicitar una interpretación.</li>
            <li>Recuerda que el tarot es una herramienta de reflexión y conocimiento, no una predicción absoluta.</li>
        </ul>

        <h3>Selector de modelos de IA de varios proveedores</h3>
        <p>TarotCaster ahora admite varios proveedores de IA para interpretaciones de tarot flexibles:</p>
        <ol>
            <li><strong>Configurar modelos:</strong> Entra en Ajustes → Configurar modelos de IA...</li>
            <li><strong>Añadir proveedor:</strong> Haz clic en "Añadir" e introduce:
                <ul>
                    <li>Nombre descriptivo (por ejemplo, "Mi Mistral")</li>
                    <li>Nombre del proveedor (Mistral, OpenAI, Groq, Ollama)</li>
                    <li>URL del endpoint (precargada para proveedores comunes)</li>
                    <li>Clave de API (obligatoria para proveedores en la nube; opcional para Ollama)</li>
                    <li>Nombre del modelo (por ejemplo, mistral-medium, gpt-4, llama3)</li>
                    <li>Temperatura y tokens máximos (ajustables)</li>
                </ul>
            </li>
            <li><strong>Establecer activo:</strong> Selecciona un modelo y haz clic en "Establecer activo"</li>
            <li><strong>Verificar estado:</strong> Ajustes → Verificar el estado del modelo de IA muestra:
                <ul>
                    <li>Detalles del modelo actualmente activo</li>
                    <li>Estado de la clave de API (verde si está configurada, rojo si falta)</li>
                    <li>Advertencias para proveedores en la nube sin clave</li>
                </ul>
            </li>
        </ol>

    )";

    contentBrowser->setHtml(instructionsText);
}

void HelpDialog::setupSpreads()
{
    setWindowTitle("Tiradas de tarot");
    titleLabel->setText("Tiradas de tarot disponibles");

    QString spreadsText = R"(
        <h2 align="center">Disposiciones de tiradas de tarot</h2>
        <hr>

        <h3>Tirada de una carta</h3>
        <p>La tirada más sencilla: se saca una sola carta para responder una pregunta específica o proporcionar una idea para el día.</p>
        <p><strong>Posición:</strong> Una carta que representa la respuesta o la idea.</p>
        <p>Esta tirada es ideal para orientación diaria, preguntas rápidas o cuando necesitas una respuesta directa sin la complejidad de varias cartas interactuando.</p>

        <h3>Tirada de tres cartas</h3>
        <p>Una tirada versátil que puede representar pasado-presente-futuro, mente-cuerpo-espíritu o situación-acción-resultado.</p>
        <p><strong>Disposición:</strong> Tres cartas en fila horizontal, leídas de izquierda a derecha.</p>
        <p><strong>Posiciones:</strong></p>
        <ol>
            <li><strong>Pasado / Mente / Situación</strong> - La carta de la izquierda representa influencias pasadas, tu estado mental o la situación actual, según el enfoque que elijas.</li>
            <li><strong>Presente / Cuerpo / Acción</strong> - La carta del centro representa tus circunstancias actuales, la realidad física o las acciones que debes considerar.</li>
            <li><strong>Futuro / Espíritu / Resultado</strong> - La carta de la derecha representa posibles desarrollos futuros, aspectos espirituales o el resultado probable de tu situación.</li>
        </ol>
        <p>Esta tirada es excelente para obtener perspectiva sobre el desarrollo de una situación a lo largo del tiempo o para entender diferentes aspectos de una pregunta.</p>

        <h3>Cruz celta</h3>
        <p>Una tirada completa de 10 cartas que ofrece una visión detallada de una situación. Esta tirada clásica presenta un panorama completo de las influencias que rodean tu pregunta.</p>
        <p><strong>Disposición:</strong> Las primeras seis cartas forman una cruz, y las cartas 7-10 están en una línea vertical a la derecha.</p>
        <img src="qrc:/images/celtic_cross.svg" alt="Disposición de Cruz celta" style="display: block; margin: 0 auto; max-width: 80%;">
        <p><strong>Posiciones:</strong></p>
        <ol>
            <li><strong>Presente</strong> - El centro de la cruz, que representa tu situación actual o el problema central.</li>
            <li><strong>Desafío</strong> - Colocada horizontalmente sobre la primera carta, muestra qué te cruza o desafía. Esta carta suele representar un obstáculo inmediato.</li>
            <li><strong>Base</strong> - Debajo del centro, muestra la base de la situación o las influencias subyacentes. Representa lo que ya está establecido.</li>
            <li><strong>Pasado Reciente</strong> - A la izquierda del centro, muestra eventos o influencias recientes que aún afectan la situación pero están comenzando a desvanecerse.</li>
            <li><strong>Corona</strong> - Sobre el centro, representa tus esperanzas, metas o el mejor resultado posible según las circunstancias actuales.</li>
            <li><strong>Futuro Próximo</strong> - A la derecha del centro, muestra influencias o eventos próximos que pronto entrarán en juego.</li>
            <li><strong>Tú mismo</strong> - La carta inferior del bastón (línea vertical a la derecha), que representa tu actitud, enfoque o cómo te ves en esta situación.</li>
            <li><strong>Entorno</strong> - Segunda desde abajo en el bastón, muestra influencias externas, actitudes de otras personas o el entorno que rodea la pregunta.</li>
            <li><strong>Esperanzas y temores</strong> - Tercera desde abajo en el bastón, revela tus expectativas, lo que esperas o lo que temes que pueda ocurrir.</li>
            <li><strong>Resultado</strong> - La carta superior del bastón, muestra el resultado final o la culminación de todas las energías de la tirada si se mantiene el curso actual.</li>
        </ol>
        <p>La cruz celta ofrece una visión completa de tu situación, examinándola desde múltiples ángulos y periodos de tiempo. Es especialmente útil para preguntas complejas con muchos factores en juego.</p>

        <h3>Herradura</h3>
        <p>Una tirada de 7 cartas en forma de herradura, centrada en un problema específico y su solución.</p>
        <p><strong>Disposición:</strong> Las cartas se disponen en forma de herradura, comenzando desde la parte inferior izquierda, subiendo en arco y terminando en la parte inferior derecha.</p>
        <img src="qrc:/images/horseshoe.svg" alt="Disposición de Herradura" style="display: block; margin: 0 auto; max-width: 80%;">
        <p><strong>Posiciones:</strong></p>
        <ol>
            <li><strong>Pasado</strong> - Posición inferior izquierda, que muestra lo que llevó a la situación actual. Esta carta revela los orígenes de tu pregunta o problema.</li>
            <li><strong>Presente</strong> - Segunda posición, subiendo, que representa la situación actual y las circunstancias inmediatas que estás tratando.</li>
            <li><strong>Influencias ocultas</strong> - Tercera posición, que revela factores de los que quizá no seas consciente y que están afectando la situación. Pueden ser motivaciones subconscientes o fuerzas externas que actúan entre bastidores.</li>
            <li><strong>Obstáculos</strong> - Posición superior central (ápice de la herradura), que muestra los desafíos o barreras principales que necesitas superar. A menudo es la carta más importante de la tirada.</li>
            <li><strong>Influencias externas</strong> - Quinta posición, bajando, que representa factores externos, la opinión de otras personas o condiciones ambientales que afectan tu situación.</li>
            <li><strong>Consejo</strong> - Sexta posición, que ofrece orientación o sugiere acciones para ayudar a resolver la situación. Esta carta ofrece pasos prácticos a considerar.</li>
            <li><strong>Resultado</strong> - Posición inferior derecha, que muestra el resultado probable si sigues el camino indicado por la tirada. Esta carta revela una posible resolución.</li>
        </ol>
        <p>La tirada de herradura es especialmente efectiva para resolver problemas, ya que identifica claramente los obstáculos y ofrece consejos específicos para avanzar.</p>

        <h3>Rueda zodiacal</h3>
        <p>Una tirada de 12 cartas, donde cada posición representa una casa del zodiaco, proporcionando información sobre diferentes áreas de la vida.</p>
        <p><strong>Disposición:</strong> Las cartas se disponen en círculo, comenzando en la posición de las 9 en punto (que representa la casa 1) y avanzando en sentido horario alrededor del círculo.</p>
        <img src="qrc:/images/zodiac.svg" alt="Disposición de Rueda zodiacal" style="display: block; margin: 0 auto; max-width: 80%;">
        <p><strong>Posiciones y significados de las casas:</strong></p>
        <ol>
            <li><strong>Casa 1 (Aries)</strong> - Yo, identidad, apariencia, comienzos. Esta carta refleja tu enfoque personal hacia la vida y cómo te presentas al mundo.</li>
            <li><strong>Casa 2 (Tauro)</strong> - Valores, posesiones, recursos, autoestima. Esta posición revela tu relación con los recursos materiales y los valores personales.</li>
            <li><strong>Casa 3 (Géminis)</strong> - Comunicación, hermanos, entorno local, aprendizaje. Esta carta muestra cómo te comunicas y procesas la información.</li>
            <li><strong>Casa 4 (Cáncer)</strong> - Hogar, familia, raíces, base emocional. Esta posición refleja tu mundo emocional interno y tu sentido de pertenencia.</li>
            <li><strong>Casa 5 (Leo)</strong> - Creatividad, placer, hijos, autoexpresión. Esta carta revela cómo te expresas creativamente y encuentras alegría.</li>
            <li><strong>Casa 6 (Virgo)</strong> - Salud, rutina diaria, servicio, trabajo. Esta posición muestra tu enfoque hacia las responsabilidades diarias y el bienestar físico.</li>
            <li><strong>Casa 7 (Libra)</strong> - Asociaciones, matrimonio, enemigos abiertos, contratos. Esta carta refleja tus relaciones uno a uno y cómo te relacionas con los demás.</li>
            <li><strong>Casa 8 (Escorpio)</strong> - Transformación, recursos compartidos, intimidad, lo oculto. Esta posición revela patrones psicológicos profundos y cómo manejas el cambio.</li>
            <li><strong>Casa 9 (Sagitario)</strong> - Filosofía, educación superior, viajes, expansión. Esta carta muestra tu visión del mundo y tu búsqueda de sentido.</li>
            <li><strong>Casa 10 (Capricornio)</strong> - Carrera, imagen pública, autoridad, logro. Esta posición refleja tus ambiciones y tu lugar en la sociedad.</li>
            <li><strong>Casa 11 (Acuario)</strong> - Amigos, grupos, esperanzas, causas humanitarias. Esta carta muestra tus conexiones sociales y tus ideales para el futuro.</li>
            <li><strong>Casa 12 (Piscis)</strong> - Inconsciente, espiritualidad, enemigos ocultos, autosabotaje. Esta posición revela tu camino espiritual y patrones inconscientes.</li>
        </ol>
        <p>Desde una perspectiva de tarot, la rueda zodiacal ofrece una lectura de vida completa, que toca todas las áreas importantes de la existencia. A diferencia de otras tiradas que se centran en una pregunta específica, esta tirada da una visión general de tus circunstancias vitales actuales y tu potencial.</p>
        <p>Cada posición de casa combina la energía de su signo zodiacal correspondiente con el significado de la carta de tarot que cae ahí. Por ejemplo, una carta de Fuerza en la Casa 10 sugeriría éxito profesional mediante paciencia y fortaleza interior, mientras que la Torre en la Casa 4 podría indicar cambios drásticos en tu vida hogareña o en tu base emocional.</p>
        <p>Esta tirada es ideal para lecturas anuales, exploración del camino de la vida o cuando buscas orientación en múltiples áreas de la vida simultáneamente.</p>
    )";

    contentBrowser->setHtml(spreadsText);
}


void HelpDialog::setupDecks() {
    setWindowTitle("Agregar mazos de tarot personalizados");
    titleLabel->setText("Cómo agregar mazos adicionales");

    QString decksDirPath = getUserDecksDirPath().toHtmlEscaped();

    QString decksText = QString(R"(
        <h2 align="center">Agrega tus propios mazos de tarot</h2>
        <hr>

        <p style="color:red; font-weight:bold; font-size:1.1em;">
            Nota: A partir de la versión 1.2.1, se recomienda usar la utilidad automática en <strong>Herramientas → Importar mazo</strong>
            para instalar y renombrar los archivos más fácilmente.
        </p>

        <h3>Preparar los archivos del mazo</h3>
        <ol>
            <li><strong>Obtén imágenes digitales</strong> del mazo de tarot que prefieras
                <ul>
                    <li>Asegúrate de tener derechos para usar estas imágenes</li>
                    <li>Se admiten formatos PNG, JPG y JPEG</li>
                    <li>Se recomienda que las imágenes tengan dimensiones consistentes</li>
                </ul>
            </li>
            <li><strong>Renombra los archivos</strong> según el formato requerido por TarotCaster:
                <ul>
                    <li><strong>Arcanos mayores (22 cartas):</strong> Nombra los archivos de <code>00.png</code> a <code>21.png</code> (o .jpg/.jpeg)</li>
                    <li><strong>Arcanos menores (56 cartas):</strong> Organízalos por palo en este orden:
                        <ul>
                            <li>Bastos: <code>22.png</code> a <code>35.png</code></li>
                            <li>Copas: <code>36.png</code> a <code>49.png</code></li>
                            <li>Espadas: <code>50.png</code> a <code>63.png</code></li>
                            <li>Oros: <code>64.png</code> a <code>77.png</code></li>
                        </ul>
                    </li>
                    <li><strong>Reverso de la carta:</strong> Incluye una imagen de reverso llamada <code>back.png</code> (o .jpg/.jpeg)</li>
                </ul>
            </li>
            <li><strong>Crea una carpeta</strong> para tu mazo con un nombre descriptivo
                <ul>
                    <li>Ejemplo: <code>MiMazoPersonalizado</code> o <code>TarotArtistico</code></li>
                    <li>Coloca ahí todas las imágenes de cartas renombradas</li>
                </ul>
            </li>
        </ol>

        <h3>Instalar tu mazo personalizado</h3>
        <p>Copia la carpeta de tu mazo preparado en el siguiente directorio:</p>
        <pre>%1</pre>
        <p>Por ejemplo, si tu mazo se llama <code>MiMazoPersonalizado</code>, la ruta completa sería:</p>
        <pre>%1/MiMazoPersonalizado</pre>
        <p>Reinicia TarotCaster; tu mazo se detectará automáticamente y estará disponible en el menú de selección de mazos.</p>

        <h3>Rutas para otras plataformas</h3>
        <p>La ubicación predeterminada para los mazos personalizados varía según el sistema operativo:</p>
        <ul>
            <li><strong>Linux (no Flatpak):</strong>
                <pre>~/.local/share/TarotCaster/decks/</pre>
            </li>
            <li><strong>Windows:</strong>
                <pre>C:\Users\&lt;username&gt;\AppData\Local\TarotCaster\decks\</pre>
            </li>
            <li><strong>macOS:</strong>
                <pre>~/Library/Application Support/TarotCaster/decks/</pre>
            </li>
        </ul>
        <p>TarotCaster creará estos directorios automáticamente en el primer inicio. Coloca la carpeta de tu mazo personalizado dentro del directorio correspondiente a tu sistema.</p>

        <h3>Detalles de la secuencia de cartas</h3>
        <p><strong>Orden de los arcanos mayores:</strong> Loco (00), Mago (01), Suma Sacerdotisa (02), etc.</p>
        <p><strong>Secuencia de cartas dentro de cada palo:</strong> As (1), 2, 3, 4, 5, 6, 7, 8, 9, 10, Paje, Caballero, Reina, Rey</p>
        <p><strong>Ejemplo:</strong> As de Bastos = <code>22.png</code>, Rey de Oros = <code>77.png</code></p>
    )").arg(decksDirPath, decksDirPath);

    contentBrowser->setHtml(decksText);
}



void HelpDialog::setupCustomSpreads() {
    setWindowTitle("Tiradas personalizadas");
    titleLabel->setText("Descripción de tus tiradas de tarot personalizadas");

    QString content = "<h2 align='center'>Tiradas de tarot personalizadas</h2><hr>";

    if (!tarotScene) {
        content += "<p align='center'><i>Error: No hay escena de tarot disponible.</i></p>";
        contentBrowser->setHtml(content);
        return;
    }

    QVector<TarotScene::CustomSpread> customSpreads = tarotScene->getCustomSpreads();

    if (customSpreads.isEmpty()) {
        content += "<p align='center'><i>No se encontraron tiradas personalizadas.</i></p>";
        content += "<p align='center'>Puedes crear tiradas personalizadas usando la opción 'Crear tirada personalizada'.</p>";
    } else {
        for (const TarotScene::CustomSpread& spread : customSpreads) {
            content += QString("<div style='margin-bottom: 30px;'>");
            content += QString("<h3 style='margin-top:0; color:#8C6D46; border-bottom: 1px solid #8C6D46;'>%1</h3>")
                           .arg(spread.name);

            if (!spread.description.isEmpty()) {
                content += QString("<p style='margin-bottom:15px;'>%1</p>")
                .arg(spread.description);
            }

            content += "<h4 style='margin-bottom:5px; color:#8C6D46;'>Posiciones de las cartas:</h4>";
            content += "<table style='border-collapse:collapse; width:100%;'>";

            for (const TarotScene::CustomSpreadPosition& pos : spread.positions) {
                content += QString("<tr><td style='padding:2px 5px; font-weight:bold; width:30px;'>%1.</td>"
                                   "<td style='padding:2px 5px; font-weight:bold;'>%2</td></tr>")
                               .arg(pos.number)
                               .arg(pos.name);

                content += QString("<tr><td></td><td style='padding:2px 5px; padding-bottom:8px;'>%1</td></tr>")
                               .arg(pos.significance);
            }

            content += "</table></div>";
        }
    }

    contentBrowser->setHtml(content);
}




void HelpDialog::setupCustomSpreadHelp() {
    setWindowTitle("Crear tiradas personalizadas");
    titleLabel->setText("Cómo crear tiradas de tarot personalizadas");

    QString content = R"(
        <h2 align='center'>Crea tus propias tiradas de tarot</h2>
        <hr>

        <p>El Diseñador de tiradas personalizadas te permite crear tiradas únicas con posiciones de cartas y significados personalizados.</p>

        <h3 style='color:#8C6D46;'>Primeros pasos</h3>
        <p>Para crear una tirada personalizada, selecciona "Crear tirada personalizada" en el menú de Tiradas. Se abrirá el diálogo del Diseñador de tiradas personalizadas.</p>

        <h3 style='color:#8C6D46;'>Paso 1: Define tu tirada</h3>
        <p>Comienza ingresando la información básica de tu tirada:</p>
        <ul>
            <li><strong>Nombre de la tirada:</strong> Da un nombre descriptivo.</li>
            <li><strong>Descripción de la tirada:</strong> Explica el propósito y el significado de tu tirada.</li>
        </ul>

        <h3 style='color:#8C6D46;'>Paso 2: Agrega posiciones de cartas</h3>
        <p>Haz clic en el botón "Agregar carta" para agregar cada posición a tu tirada. Para cada posición:</p>
        <ul>
            <li>Aparecerá una carta en el área de lectura</li>
            <li>Arrastra la carta para colocarla donde quieras en la tirada</li>
            <li>La posición se agregará a la lista "Posiciones definidas"</li>
        </ul>

        <h3 style='color:#8C6D46;'>Paso 3: Define cada posición</h3>
        <p>Selecciona cada posición en la lista "Posiciones definidas" para editar sus detalles:</p>
        <ul>
            <li><strong>Nombre de la posición:</strong> Da a cada posición un nombre significativo (por ejemplo, "Influencias pasadas", "Situación actual")</li>
            <li><strong>Significancia de la posición:</strong> Explica qué representa esta posición en tu tirada</li>
        </ul>
        <p>La carta seleccionada se destacará en el área de lectura, para que sea fácil identificar qué posición estás editando.</p>

        <h3 style='color:#8C6D46;'>Paso 4: Guarda tu tirada</h3>
        <p>Cuando hayas agregado todas las posiciones y definido sus significados:</p>
        <ul>
            <li>Revisa la disposición de tu tirada en el área de lectura</li>
            <li>Asegúrate de que todas las posiciones tengan nombres y descripciones de significancia</li>
            <li>Haz clic en "Guardar tirada" para guardar tu tirada personalizada</li>
        </ul>

        <h3 style='color:#8C6D46;'>Gestión de tiradas personalizadas</h3>
        <p>Puedes gestionar tus tiradas personalizadas guardadas haciendo clic en el botón "Gestionar tiradas" en el Diseñador de tiradas personalizadas. Esto te permite:</p>
        <ul>
            <li>Ver una lista de todas tus tiradas personalizadas</li>
            <li>Eliminar las tiradas que ya no necesites</li>
        </ul>

        <h3 style='color:#8C6D46;'>Uso de tus tiradas personalizadas</h3>
        <p>Tus tiradas personalizadas aparecerán en el menú de Tiradas. Selecciona tu tirada personalizada para realizar una lectura con tu disposición personalizada.</p>

        <p style='margin-top:20px;'><i>Nota: Las tiradas personalizadas se guardan automáticamente y estarán disponibles la próxima vez que abras la aplicación.</i></p>
    )";

    contentBrowser->setHtml(content);
}


void HelpDialog::setupChangelogHelp()
{
    setWindowTitle("Historial de versiones");
    titleLabel->setText("Historial de versiones de TarotCaster");
    QString content = R"(
        <h2 align='center'>Historial de versiones</h2>
        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.3.0 - 22 de septiembre de 2026</h3>
        <h4>Escala de interfaz</h4>
        <ul>
            <li><strong>Escala ajustable:</strong> nuevo menú para cambiar la escala de la interfaz de 0.5 a 3.0, con aviso para reiniciar.</li>
            <li><strong>Botón para copiar comando:</strong> el diálogo de reinicio incluye un botón para copiar el comando que restablece la configuración si la interfaz deja de ser usable.</li>
            <li><strong>Restablecer configuración:</strong> nueva opción de menú para borrar toda la configuración y reiniciar.</li>
        </ul>

        <h4>Tamaño de fuente</h4>
        <ul>
            <li><strong>Fuente ajustable:</strong> nueva opción para cambiar la fuente de la aplicación de 6 a 32 puntos, con vista previa en vivo.</li>
            <li><strong>Botón predeterminado:</strong> restaura el tamaño de fuente predeterminado de la plataforma con un clic.</li>
        </ul>

        <h4>Interfaz reorganizada</h4>
        <ul>
            <li><strong>Agrupación de menús:</strong> la configuración está en el menú Ajustes y las herramientas en el menú Herramientas.</li>
            <li><strong>Títulos de paneles:</strong> los paneles usan widgets de título personalizados para aplicar bien la fuente.</li>
        </ul>

        <h4>Dependencias actualizadas</h4>
        <ul>
            <li><strong>KDE Runtime SDK:</strong> actualizado a la versión 6.11.</li>
        </ul>

        <h4>Correcciones</h4>
        <ul>
            <li><strong>Lista desplegable:</strong> el efecto al pasar el cursor y la selección ahora se ven con el color de resaltado adecuado.</li>
            <li><strong>Casillas de verificación:</strong> apariencia mejorada.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.9 - 10 de junio de 2026</h3>
        <h4>Escalado dinámico de cartas</h4>
        <ul>
            <li><strong>Según resolución:</strong> las cartas ahora se escalan dinámicamente: 10% del ancho de la pantalla y 15% del alto, en lugar de usar 150x225 píxeles fijo.</li>
            <li><strong>Tiradas adaptables:</strong> Cruz celta, Herradura y Rueda zodiacal ajustan automáticamente el espaciado y las posiciones según el tamaño de las cartas.</li>
            <li><strong>Vista de mazo completa:</strong> el número de cartas por fila se calcula según el ancho de la pantalla (6 a 10 cartas).</li>
            <li><strong>Renderizado nítido:</strong> opciones de renderizado optimizados para imágenes claras en todas las pantallas.</li>
        </ul>

        <h3 style='color:#8C6D46;'>Versión 1.2.8 - 25 de mayo de 2026</h3>
        <h4>Ventana emergente unificada para carta extra y significador</h4>
        <ul>
            <li><strong>Doble propósito:</strong> un solo diálogo para cartas extra aleatorias y asignación de significador.</li>
            <li><strong>Título editable:</strong> el usuario puede personalizar el título de la ventana con el botón de edición.</li>
            <li><strong>Selector desplegable:</strong> elige cualquier carta 00-77; muestra el número cuando está cerrado y el nombre completo cuando se expande.</li>
            <li><strong>Información al pasar el cursor:</strong> muestra el nombre completo de la carta sobre los elementos del selector.</li>
            <li><strong>Actualización instantánea:</strong> la imagen de la carta cambia de inmediato al cambiar la selección.</li>
            <li><strong>Permanece abierta:</strong> la ventana sigue abierta al cambiar de tirada; se puede minimizar o maximizar desde la barra de título.</li>
        </ul>

        <h4>Compartir en redes sociales</h4>
        <ul>
            <li><strong>Muchas plataformas:</strong> compartir en Twitter, Facebook, Reddit, WhatsApp, Telegram, Instagram y correo electrónico.</li>
            <li><strong>Acciones de utilidad:</strong> copiar al portapapeles, guardar como archivo PNG y abrir la carpeta de capturas de pantalla.</li>
            <li><strong>Mensaje personalizado:</strong> editor de texto editable para agregar descripciones personalizadas.</li>
            <li><strong>Atribución automática:</strong> se agrega automáticamente un enlace a GitHub al texto compartido.</li>
            <li><strong>Archivos con fecha y hora:</strong> las capturas se guardan con la fecha y hora en el nombre del archivo.</li>
            <li><strong>Cuadrícula de iconos:</strong> botones de plataforma con efectos al pasar el cursor en una cuadrícula limpia.</li>
        </ul>

        <h4>Mejoras de estilo</h4>
        <ul>
            <li><strong>Tema oscuro:</strong> diálogo emergente unificado con el esquema dorado sobre negro de toda la aplicación.</li>
            <li><strong>Alturas consistentes:</strong> listas desplegables con altura fija de 16 px en todos los diálogos.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.7 - 17 de mayo de 2026</h3>
        <h4>Ver tirada con otro mazo</h4>
        <ul>
            <li><strong>Comparar mazos:</strong> ver cualquier tirada existente con cualquier mazo instalado.</li>
            <li><strong>Diálogo no modal:</strong> solicitud simple para seleccionar otro mazo.</li>
            <li><strong>Redibujo instantáneo:</strong> la tirada se redibuja de inmediato con el mazo seleccionado.</li>
        </ul>

        <h4>Importar cartas físicas</h4>
        <ul>
            <li><strong>Asignación manual:</strong> asignar cartas de tarot físicas (00-77) a las posiciones de la tirada.</li>
            <li><strong>Derecha o invertida:</strong> cambiar la orientación de cada carta asignada.</li>
            <li><strong>Prevenir duplicados:</strong> evita asignar la misma carta a varias posiciones.</li>
            <li><strong>Validación:</strong> asegura que todas las posiciones tengan cartas antes de guardar.</li>
            <li><strong>Guardar como .tarot:</strong> exporta las tiradas importadas al formato estándar .tarot.</li>
            <li><strong>Entrada automática en el diario:</strong> crea automáticamente una entrada en el diario para las lecturas importadas.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.6 - 12 de mayo de 2026</h3>
        <h4>Sistema de diario</h4>
        <ul>
            <li><strong>Registrar lecturas:</strong> guarda las lecturas automáticamente con el tipo de tirada y el mazo utilizado.</li>
            <li><strong>Vista de calendario:</strong> indicadores visuales (asteriscos dorados) en las fechas con entradas.</li>
            <li><strong>Explorar y buscar:</strong> navega por entradas anteriores por fecha y agrega notas personales a cualquier fecha.</li>
            <li><strong>Restaurar al instante:</strong> haz clic en "Cargar lectura" desde cualquier entrada del diario para restaurar una tirada guardada.</li>
        </ul>

        <h4>Ver tirada con otro mazo</h4>
        <ul>
            <li><strong>Comparar mazos:</strong> ver cualquier tirada existente con cualquier mazo instalado.</li>
            <li><strong>Diálogo no modal:</strong> solicitud simple para seleccionar otro mazo.</li>
            <li><strong>Redibujo instantáneo:</strong> la tirada se redibuja de inmediato con el mazo seleccionado.</li>
        </ul>

        <h4>Mejoras de interfaz</h4>
        <ul>
            <li><strong>Diario redimensionable:</strong> diseño QSplitter con calendario y entradas ajustables.</li>
            <li><strong>Control amarillo:</strong> mayor claridad visual para redimensionar el divisor.</li>
            <li><strong>Eliminar todas las entradas:</strong> borrado rápido de todas las entradas del diario de una fecha seleccionada.</li>
            <li><strong>Enlaces con estilo:</strong> entradas en HTML con botones "Cargar lectura" con estilo CSS.</li>
        </ul>

        <h4>Cambios técnicos</h4>
        <ul>
            <li>Se agregó el singleton <code>JournalManager</code> para almacenamiento JSON persistente.</li>
            <li>Se agregó la subclase <code>JournalCalendar</code> con <code>paintCell()</code> personalizado para indicadores de fecha.</li>
            <li>Se agregó <code>loadReading(const QString&amp; filePath)</code> para cargar archivos directamente.</li>
            <li>Las entradas del diario guardan: fecha y hora, tipo de tirada, nombre del mazo, ruta del archivo y notas.</li>
            <li>Se guarda automáticamente una entrada en el diario al guardar una lectura.</li>
        </ul>

        <h4>Correcciones de errores</h4>
        <ul>
            <li>Se corrigió el calendario que no mostraba indicadores en fechas con entradas.</li>
            <li>Se corrigió el manejo de enlaces en QTextBrowser.</li>
            <li>El diálogo del diario ahora se oculta en lugar de cerrarse para reabrirse más rápido.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.5 - 26 de abril de 2026</h3>
        <h4>Integración con el sistema de archivos</h4>
        <ul>
            <li><strong>Abrir directorio de datos:</strong> abre la carpeta de datos del usuario en el administrador de archivos nativo (compatible con Nautilus, Dolphin y Thunar).</li>
            <li><strong>Crear enlace simbólico de datos:</strong> crea un enlace simbólico desde el sandbox de Flatpak a cualquier ubicación del directorio personal.</li>
            <li>Acceso sencillo para copias de seguridad, sincronización o gestión manual de mazos.</li>
        </ul>

        <h4>Mejoras de interfaz</h4>
        <ul>
            <li><strong>Interfaz más limpia:</strong> "Hazle una pregunta a la IA" se movió a un diálogo dedicado.</li>
            <li>Reduce la saturación de la ventana principal para una interacción más enfocada.</li>
        </ul>

        <h4>Correcciones de errores</h4>
        <ul>
            <li>Se corrigió un fallo crítico al guardar lecturas sin abrir primero el diálogo de preguntas.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.4 - 26 de abril de 2026</h3>
        <h4>Integración con el sistema de archivos</h4>
        <ul>
            <li><strong>Abrir directorio de datos:</strong> abre la carpeta de datos del usuario en el administrador de archivos nativo (compatible con Nautilus, Dolphin y Thunar).</li>
            <li><strong>Crear enlace simbólico de datos:</strong> crea un enlace simbólico desde el sandbox de Flatpak a cualquier ubicación del directorio personal.</li>
            <li>Acceso sencillo para copias de seguridad, sincronización o gestión manual de mazos.</li>
        </ul>

        <h4>Mejoras de interfaz</h4>
        <ul>
            <li><strong>Interfaz más limpia:</strong> "Hazle una pregunta a la IA" se movió a un diálogo dedicado.</li>
            <li>Reduce la saturación de la ventana principal para una interacción más enfocada.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.3 - 3 de marzo de 2026</h3>
        <h4>Integración de IA con varios proveedores</h4>
        <ul>
            <li><strong>Diálogo selector de modelos:</strong> agregar, editar, eliminar y establecer modelos de IA activos.</li>
            <li><strong>Compatibilidad con proveedores:</strong> Mistral, OpenAI (ChatGPT), Groq, Ollama (local) y cualquier API compatible con OpenAI.</li>
            <li><strong>Configuración dinámica:</strong> endpoint, clave API, nombre del modelo, temperatura y tokens máximo se guardan en QSettings.</li>
            <li><strong>Refactor de API:</strong> TarotAPI ahora es independiente del proveedor e incluye el método loadActiveModel().</li>
            <li><strong>Verificación de estado:</strong> "Verificar el estado del modelo de IA" muestra los detalles del modelo activo y advertencias sobre la clave API.</li>
        </ul>

        <h4>Tarot Visconti de dominio público</h4>
        <ul>
            <li><strong>Mazo histórico:</strong> se agregó el mazo completo de tarot Visconti-Sforza (siglo XV, dominio público).</li>
            <li><strong>Alta resolución:</strong> imágenes escaneadas auténticas correctamente integradas.</li>
            <li><strong>Selector de mazos:</strong> Visconti está disponible junto a los mazos existentes.</li>
        </ul>

        <h4>Diseñador de tiradas personalizadas - Depurado por completo</h4>
        <ul>
            <li><strong>Reestructuración completa:</strong> se corrigieron todos los problemas conocidos; ahora funciona sin fallas.</li>
            <li><strong>Arrastrar y soltar:</strong> posicionamiento de cartas con precisión de píxeles y serialización adecuada.</li>
            <li><strong>Gestión de posiciones:</strong> nombres y descripciones se guardan correctamente.</li>
            <li><strong>Validación y vista previa:</strong> la validación de la tirada asegura un diseño correcto antes de usarla.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.2 - 29 de octubre de 2025</h3>
        <h4>Actualizaciones técnicas</h4>
        <ul>
            <li><strong>KDE Runtime actualizado:</strong>
                <ul>
                    <li>Se actualizó el runtime KDE Flatpak a la versión 6.9 para mejorar el rendimiento y la compatibilidad.</li>
                    <li>Garantiza mejor integración con el sistema y seguridad a largo plazo.</li>
                </ul>
            </li>
            <li><strong>Nueva función: cuadro de preguntas:</strong>
                <ul>
                    <li>Se agregó un cuadro de preguntas para que el usuario defina una pregunta antes de tirar las cartas.</li>
                    <li>La IA interpretará la tirada tomando en cuenta la pregunta del usuario.</li>
                </ul>
            </li>
        </ul>

        <h4>Mayor capacidad de respuesta de la IA</h4>
        <ul>
            <li>Se actualizó la clase MistralAPI para aumentar el límite de tokens asignados a las respuestas de la IA.</li>
            <li>Permite interpretaciones de tiradas más detalladas y completas.</li>
            <li>Maneja mejor lecturas largas y profundas sin truncarlas.</li>
        </ul>

        <h4>Mejoras visuales</h4>
        <ul>
            <li><strong>Renderizado HTML para respuestas de IA:</strong>
                <ul>
                    <li>Se implementó la conversión de markdown a HTML para las interpretaciones de tiradas de la IA.</li>
                    <li>Ofrece una presentación visual atractiva de las lecturas de tarot con formato adecuado.</li>
                    <li>Mejora la legibilidad y presentación del contenido generado por IA.</li>
                </ul>
            </li>
        </ul>

        <h4>Mejoras técnicas</h4>
        <ul>
            <li>Se realizó una limpieza y optimización integral del código.</li>
            <li>Varias mejoras internas para estabilidad y mantenibilidad.</li>
            <li>Se refinaron funciones existentes para una experiencia de usuario más fluida.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.1 - 31 de julio de 2025</h3>
        <h4>Nuevas funciones</h4>
        <ul>
            <li><strong>Compatibilidad con mazo Sola Busca:</strong>
                <ul>
                    <li>Se agregó compatibilidad completa con el mazo histórico Sola Busca.</li>
                    <li>Imágenes obtenidas de Wikimedia Commons y renderizadas con alta fidelidad.</li>
                    <li>Mazo seleccionable desde el gestor de mazos junto a Rider-Waite y Marseille.</li>
                </ul>
            </li>
            <li><strong>Control de zoom universal:</strong>
                <ul>
                    <li>Se agregó un control global de zoom para definir la escala general de las cartas.</li>
                    <li>Afecta a todas las cartas de la tirada de manera uniforme para mayor comodidad visual.</li>
                </ul>
            </li>
            <li><strong>Opción para intercambiar Fortaleza–Justicia:</strong>
                <ul>
                    <li>Se agregó una casilla para intercambiar las cartas VIII y XI (Fortaleza y Justicia).</li>
                    <li>Compatible con órdenes históricas de mazos como el Tarot de Marseille.</li>
                    <li>El intercambio se aplica dinámicamente según el mazo seleccionado, cuando corresponde.</li>
                </ul>
            </li>
            <li><strong>Controles de visibilidad de paneles:</strong>
                <ul>
                    <li>En el menú <strong>Ver</strong>, el usuario puede alternar la visibilidad de los paneles izquierdo y derecho.</li>
                    <li>Permite concentrarse en la tirada sin distracciones de la interfaz.</li>
                </ul>
            </li>
            <li><strong>Diálogo de utilidad para renombrar mazos:</strong>
                <ul>
                    <li>Nueva herramienta en Herramientas → Importar mazo para ayudar a renombrar las cartas de mazos digitales personalizados.</li>
                    <li>Convierte automáticamente los nombres de archivo a la convención utilizada por TarotCaster.</li>
                    <li>Garantiza importación suave y compatibilidad con las funciones de la aplicación.</li>
                </ul>
            </li>
        </ul>

        <h4>Mejoras visuales y técnicas</h4>
        <ul>
            <li>Se mejoró la claridad de renderizado de las cartas con escalado y antialiasing actualizados.</li>
            <li>Mayor nitidez y detalle en todos los mazos, especialmente con zoom alto.</li>
            <li>Se continuó optimizando el pipeline de renderizado para un rendimiento más fluido.</li>
            <li>Limpieza general del código y ajustes menores para mejor mantenibilidad y estabilidad.</li>
        </ul>

        <hr>

        <h3 style='color:#8C6D46;'>Versión 1.2.0 - 16 de mayo de 2025</h3>
        <h4>Nuevas funciones</h4>
        <ul>
            <li><strong>Diseñador de tiradas personalizadas:</strong>
                <ul>
                    <li>Los usuarios ahora pueden crear y guardar sus propios diseños de cartas personalizados.</li>
                    <li>Interfaz intuitiva de arrastrar y soltar para posicionar cartas.</li>
                    <li>Opción para nombrar y describir el significado espiritual de cada posición.</li>
                    <li>Guardar y cargar tiradas personalizadas para futuras lecturas.</li>
                    <li>Compartir tiradas personalizadas con otros usuarios.</li>
                </ul>
            </li>
            <li><strong>Función de zoom por carta:</strong>
                <ul>
                    <li>Los usuarios pueden usar Ctrl + rueda del ratón sobre una carta para examinar detalles.</li>
                    <li>El zoom comienza en el nivel de aumento de enfoque (1.5x) y puede llegar hasta 3x.</li>
                    <li>Las cartas regresan automáticamente a su tamaño normal al dejar de pasar el cursor.</li>
                    <li>El zoom afecta solo a la carta que se examina, no a toda la tirada.</li>
                </ul>
            </li>
        </ul>

        <h4>Mejoras visuales</h4>
        <ul>
            <li>Renderizado de cartas optimizado con pre-escalado para mejorar el rendimiento y la calidad de imagen.</li>
            <li>Se mantuvo el efecto al pasar el cursor de alta calidad con sombra dorada de resaltado.</li>
            <li>Se garantizan transiciones suaves entre los estados normal y resaltado de las cartas.</li>
            <li>Se implementó renderizado OpenGL para un rendimiento gráfico acelerado por hardware.</li>
        </ul>

        <h4>Mejoras técnicas</h4>
        <ul>
                        <li>Se implementó el manejo adecuado de eventos de rueda del ratón en los elementos de cartas.</li>
            <li>Se garantizó la compatibilidad entre los efectos al pasar el cursor y la función de zoom.</li>
            <li>Se mantuvo la consistencia visual de las sombras durante el zoom.</li>
            <li>Renderizado optimizado con Qt::SmoothTransformation para mostrar cartas de alta calidad.</li>
            <li>Se habilitó la aceleración OpenGL para animaciones y efectos más fluidos.</li>
            <li>Se utilizó composición acelerada por GPU para sombras y transparencia.</li>
            <li>Se agregó una ruta de renderizado alternativa para sistemas sin compatibilidad OpenGL.</li>
            <li>Se implementó un sistema de pre-escalado que escala todas las imágenes de cartas una vez al cargar.</li>
            <li>Se agregó almacenamiento para imágenes pre-escaladas y eliminar operaciones de escalado redundantes.</li>
        </ul>

         <h4>Experiencia de usuario</h4>
        <ul>
        <li>Mejora la capacidad de examinar cartas conservando el contexto de las tiradas.</li>
        <li>Mejora la accesibilidad al permitir que los usuarios vean los detalles de las cartas con mayor claridad.</li>
        <li>Se mantiene un modelo de interacción intuitivo con retroalimentación visual consistente.</li>
        <li>Se mejoró considerablemente la fluidez de animaciones y la capacidad de respuesta general.</li>
        <li>Se redujo el uso de CPU durante animaciones y transiciones de cartas.</li>
        </ul>

        <h4>Requisitos del sistema</h4>
        <ul>
            <li>Se agregó compatibilidad con aceleración por hardware en sistemas compatibles.</li>
            <li>Se mantuvo la compatibilidad con sistemas que no tienen hardware gráfico dedicado.</li>
        </ul>

        <hr>
        <h3 style='color:#8C6D46;'>Versión 1.1.0 - 29 de abril de 2025</h3>
        <p>Versión inicial de TarotCaster.</p>
    )";
    contentBrowser->setHtml(content);
}

