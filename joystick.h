#pragma once // Évite d'inclure ce fichier plusieurs fois

#include <QObject>
#include <QString>
#include <QVector>

class QSocketNotifier; // Déclaration anticipée : outil Qt qui surveille un fichier/descripteur

// Accès à un joystick Linux via l'API /dev/input/jsN (linux/joystick.h).
// Aucune dépendance autre que Qt Core, pas de thread : les événements sont
// lus dans la boucle d'événements Qt grâce à un QSocketNotifier.
class Joystick : public QObject
{
    Q_OBJECT // Active les signaux/slots et les propriétés
    // Propriétés exposées à Qt (utilisables par exemple en QML). Elles sont lisibles
    // et préviennent quand elles changent via le signal openChanged.
    Q_PROPERTY(bool open READ isOpen NOTIFY openChanged)
    Q_PROPERTY(QString name READ name NOTIFY openChanged)
    Q_PROPERTY(int axisCount READ axisCount NOTIFY openChanged)
    Q_PROPERTY(int buttonCount READ buttonCount NOTIFY openChanged)

public:
    explicit Joystick(QObject *parent = nullptr);
    ~Joystick() override;

    // Ouvre par exemple "/dev/input/js0". Retourne false en cas d'échec
    // (errorString() donne la raison).
    bool open(const QString &device = QStringLiteral("/dev/input/js0"));
    void close(); // Ferme le joystick et libère les ressources

    // Petites fonctions d'accès (getters) aux informations du joystick
    bool isOpen() const { return m_fd >= 0; }          // Ouvert si le descripteur de fichier est valide
    QString name() const { return m_name; }            // Nom du joystick (ex : "Thrustmaster ...")
    QString device() const { return m_device; }        // Chemin du périphérique (ex : /dev/input/js0)
    int axisCount() const { return m_axes.size(); }    // Nombre d'axes (manche, palonnier, manette des gaz...)
    int buttonCount() const { return m_buttons.size(); } // Nombre de boutons
    QString errorString() const { return m_error; }    // Dernier message d'erreur

    // Dernier état connu. Axes normalisés dans [-1.0, 1.0].
    double axis(int index) const;
    bool button(int index) const;

    // Liste des périphériques /dev/input/js* présents.
    static QStringList availableDevices();

signals:
    // ★ Ce signal est celui utilisé par MainWindow pour faire bouger le slider. ★
    // `initial` vaut true pour les événements synthétiques envoyés par le
    // noyau à l'ouverture (état de départ).
    void axisChanged(int index, double value, bool initial);   // Un axe a bougé
    void buttonChanged(int index, bool pressed, bool initial); // Un bouton a été pressé/relâché

    void openChanged(bool open); // Le joystick vient d'être ouvert ou fermé
    // Émis quand le joystick est débranché (ENODEV) ou en cas d'erreur de lecture.
    void disconnected();

private slots:
    void onReadable(); // Appelé par Qt quand le joystick a des données à lire

private:
    void fail(const QString &message); // Gère une erreur grave : ferme et prévient

    int m_fd = -1;                       // Descripteur de fichier du joystick (-1 = fermé)
    QSocketNotifier *m_notifier = nullptr; // Surveille m_fd et réveille onReadable() quand il y a des données
    QString m_device;                    // Chemin du périphérique ouvert
    QString m_name;                      // Nom du joystick
    QString m_error;                     // Dernier message d'erreur
    QVector<double> m_axes;              // Dernière valeur connue de chaque axe
    QVector<bool> m_buttons;             // Dernier état connu de chaque bouton
};
