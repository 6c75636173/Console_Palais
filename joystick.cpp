#include "joystick.h"

#include <QDir>
#include <QSocketNotifier>

#include <cerrno>            // errno : code de la dernière erreur système
#include <cstring>           // strerror, strncpy
#include <fcntl.h>           // open() et ses options (O_RDONLY...)
#include <linux/joystick.h>  // Définitions du noyau Linux pour les joysticks (js_event, JSIOCG...)
#include <sys/ioctl.h>       // ioctl() : pose des questions au pilote du périphérique
#include <unistd.h>          // read(), close()

// Constructeur : rien de spécial à faire, le joystick n'est pas encore ouvert.
Joystick::Joystick(QObject *parent)
    : QObject(parent)
{
}

// Destructeur : on s'assure que le joystick est bien fermé.
Joystick::~Joystick()
{
    close();
}

// Cherche tous les fichiers /dev/input/js0, js1... et renvoie leurs chemins.
QStringList Joystick::availableDevices()
{
    QStringList result;
    const QDir dir(QStringLiteral("/dev/input"));
    // Liste les fichiers dont le nom commence par "js" (QDir::System car ce sont des fichiers spéciaux)
    const auto entries = dir.entryList({QStringLiteral("js*")}, QDir::System | QDir::Files,
                                       QDir::Name);
    for (const QString &e : entries)
        result << dir.absoluteFilePath(e); // Transforme "js0" en "/dev/input/js0"
    return result;
}

// Ouvre le joystick. Renvoie true si ça a marché.
bool Joystick::open(const QString &device)
{
    close();         // Ferme un éventuel joystick déjà ouvert
    m_error.clear(); // Efface l'ancienne erreur

    // Non bloquant : on lit tout ce qui est disponible puis on rend la main.
    // (sous Linux, un joystick est un "fichier" qu'on ouvre en lecture seule)
    const int fd = ::open(device.toLocal8Bit().constData(), O_RDONLY | O_NONBLOCK | O_CLOEXEC);
    if (fd < 0) { // Échec : fichier absent, pas les droits...
        m_error = QStringLiteral("%1 : %2").arg(device, QString::fromLocal8Bit(strerror(errno)));
        return false;
    }

    unsigned char axes = 0;
    unsigned char buttons = 0;
    char name[128] = {};
    // On demande au pilote combien d'axes et de boutons a le joystick.
    // Si ça échoue, ce n'est pas un joystick.
    if (ioctl(fd, JSIOCGAXES, &axes) < 0 || ioctl(fd, JSIOCGBUTTONS, &buttons) < 0) {
        m_error = QStringLiteral("%1 n'est pas un joystick : %2")
        .arg(device, QString::fromLocal8Bit(strerror(errno)));
        ::close(fd);
        return false;
    }
    // On demande aussi son nom ; s'il n'est pas disponible, on met un nom par défaut.
    if (ioctl(fd, JSIOCGNAME(sizeof(name)), name) < 0)
        std::strncpy(name, "Joystick inconnu", sizeof(name) - 1);

    // Tout s'est bien passé : on mémorise les informations.
    m_fd = fd;
    m_device = device;
    m_name = QString::fromLocal8Bit(name);
    m_axes = QVector<double>(axes, 0.0);        // Un tableau de valeurs, toutes à 0 au départ
    m_buttons = QVector<bool>(buttons, false);  // Tous les boutons relâchés au départ

    // Qt surveille le fichier du joystick : dès qu'il y a des données à lire
    // (le joystick a bougé), il appelle onReadable().
    m_notifier = new QSocketNotifier(m_fd, QSocketNotifier::Read, this);
    connect(m_notifier, &QSocketNotifier::activated, this, &Joystick::onReadable);

    emit openChanged(true); // Prévient les autres objets que le joystick est ouvert
    return true;
}

// Ferme le joystick et remet tout à zéro.
void Joystick::close()
{
    if (m_fd < 0) // Déjà fermé : rien à faire
        return;

    delete m_notifier; // Arrête la surveillance du fichier
    m_notifier = nullptr;
    ::close(m_fd);     // Ferme le fichier
    m_fd = -1;

    m_name.clear();
    m_axes.clear();
    m_buttons.clear();
    emit openChanged(false); // Prévient que le joystick est fermé
}

// Renvoie la dernière valeur de l'axe demandé (0.0 si l'index est invalide).
double Joystick::axis(int index) const
{
    return (index >= 0 && index < m_axes.size()) ? m_axes[index] : 0.0;
}

// Renvoie l'état du bouton demandé (false si l'index est invalide).
bool Joystick::button(int index) const
{
    return (index >= 0 && index < m_buttons.size()) ? m_buttons[index] : false;
}

// Appelée en cas de problème grave (ex : joystick débranché).
void Joystick::fail(const QString &message)
{
    m_error = message;
    close();             // Ferme tout
    emit disconnected(); // Prévient le reste du programme
}

// ★ LECTURE DES DONNÉES DU JOYSTICK ★
// Appelée automatiquement par Qt (via le QSocketNotifier) dès que le joystick a
// envoyé quelque chose. C'est ici que les mouvements sont lus puis transmis
// au reste du programme sous forme de signaux.
void Joystick::onReadable()
{
    struct js_event ev; // Un événement joystick du noyau : type, numéro d'axe/bouton, valeur

    // Le noyau livre des événements entiers ; on vide la file jusqu'à EAGAIN.
    while (m_fd >= 0) {
        // Lit un événement. n = nombre d'octets lus.
        const ssize_t n = ::read(m_fd, &ev, sizeof(ev));
        if (n == static_cast<ssize_t>(sizeof(ev))) { // Un événement complet a été lu
            // JS_EVENT_INIT marque les événements envoyés à l'ouverture (état de départ)
            const bool initial = ev.type & JS_EVENT_INIT;
            // On retire ce marqueur pour connaître le vrai type : axe ou bouton
            switch (ev.type & ~JS_EVENT_INIT) {
            case JS_EVENT_AXIS: // Un axe a bougé
                if (ev.number < m_axes.size()) {
                    // ev.value va de -32767 à +32767. On le divise par 32767
                    // pour obtenir un nombre entre -1.0 et +1.0 (qBound évite de dépasser).
                    const double v = qBound(-1.0, ev.value / 32767.0, 1.0);
                    m_axes[ev.number] = v; // On mémorise la nouvelle valeur
                    // ★ ENVOI DE LA POSITION DE L'AXE AU RESTE DU PROGRAMME ★
                    // Ce signal est reçu par MainWindow::updateAxis(), qui bouge le slider.
                    emit axisChanged(ev.number, v, initial);
                }
                break;
            case JS_EVENT_BUTTON: // Un bouton a été pressé ou relâché
                if (ev.number < m_buttons.size()) {
                    const bool pressed = ev.value != 0; // 0 = relâché, sinon pressé
                    m_buttons[ev.number] = pressed;
                    emit buttonChanged(ev.number, pressed, initial); // (non utilisé par l'application pour l'instant)
                }
                break;
            }
            continue; // On repasse au début de la boucle pour lire l'événement suivant
        }

        if (n < 0 && errno == EINTR)
            continue; // Lecture interrompue par un signal système : on réessaie
        if (n < 0 && errno == EAGAIN)
            return; // plus rien à lire pour l'instant
        // Tout autre cas = vraie erreur
        if (n < 0)
            fail(QStringLiteral("Lecture impossible : %1")
                     .arg(QString::fromLocal8Bit(strerror(errno)))); // ENODEV = débranché
        else
            fail(QStringLiteral("Fin de flux inattendue")); // read() a renvoyé 0 ou une lecture partielle
        return;
    }
}
