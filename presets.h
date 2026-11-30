#ifndef PRESETS_H
#define PRESETS_H

#include <QDialog>
#include <QList>
#include <QString>
#include <QVector>

class QCheckBox;
class QLineEdit;
class QListWidget;
class QPushButton;

// Les deux types de machines qui ont des presets.
// Gobo 1 et Gobo 2 sont le même modèle : ils partagent la même liste de presets.
enum class TypeAppareil { Gobo, BouleDisco };

// Un canal DMX "présentable" dans la fenêtre d'enregistrement
struct CanalPreset {
    QString libelle;   // texte affiché à côté de la case
    int canal;         // numéro du canal DMX (relatif au canal de départ)
};

// Un preset : un nom + une valeur par canal DMX (indexée par numéro de canal)
struct Preset {
    QString nom;
    QVector<int> valeurs;
};

namespace PresetStore {
    QList<CanalPreset> canaux(TypeAppareil type);   // dans l'ordre d'affichage
    int nbCanaux(TypeAppareil type);                // 6 pour un gobo, 9 pour la boule disco
    QString cheminFichier();                        // où est le fichier de sauvegarde

    QList<Preset> charger(TypeAppareil type);
    bool enregistrer(TypeAppareil type, const Preset &preset); // remplace si le nom existe déjà
    bool supprimer(TypeAppareil type, const QString &nom);
}

// ---------------------------------------------------------------------------
// Fenêtre "Enregistrer nouveau"
// ---------------------------------------------------------------------------
class PresetSaveDialog : public QDialog
{
    Q_OBJECT
public:
    PresetSaveDialog(TypeAppareil type,
                     const QVector<int> &valeursActuelles,
                     const QString &titreAppareil,
                     QWidget *parent = nullptr);

    void accept() override;

private:
    TypeAppareil mType;
    QVector<int> mValeurs;
    QList<QCheckBox *> mCases;   // même ordre que PresetStore::canaux()
    QLineEdit *mNom;
};

// ---------------------------------------------------------------------------
// Fenêtre "Liste"
// ---------------------------------------------------------------------------
class PresetListDialog : public QDialog
{
    Q_OBJECT
public:
    PresetListDialog(TypeAppareil type, const QString &titreAppareil,
                     QWidget *parent = nullptr);

signals:
    void appliquerDemande(const QVector<int> &valeurs);

private slots:
    void appliquer();
    void supprimer();
    void majBoutons();

private:
    void remplir();

    TypeAppareil mType;
    QList<Preset> mPresets;
    QListWidget *mListe;
    QPushButton *mBtnAppliquer;
    QPushButton *mBtnSupprimer;
};

#endif // PRESETS_H
