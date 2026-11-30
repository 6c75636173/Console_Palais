#include "presets.h"

#include <QCheckBox>
#include <QDialogButtonBox>
#include <QDir>
#include <QFileInfo>
#include <QGridLayout>
#include <QHBoxLayout>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QLabel>
#include <QLineEdit>
#include <QListWidget>
#include <QMessageBox>
#include <QPushButton>
#include <QSaveFile>
#include <QStandardPaths>
#include <QVBoxLayout>

// ===========================================================================
// Stockage
// ===========================================================================
namespace {

QString cleJson(TypeAppareil type)
{
    return type == TypeAppareil::Gobo ? QStringLiteral("gobo")
                                      : QStringLiteral("boule_disco");
}

QJsonObject lireFichier()
{
    QFile f(PresetStore::cheminFichier());
    if (!f.open(QIODevice::ReadOnly))
        return QJsonObject();
    const QJsonDocument doc = QJsonDocument::fromJson(f.readAll());
    return doc.isObject() ? doc.object() : QJsonObject();
}

bool ecrireFichier(const QJsonObject &racine)
{
    QDir().mkpath(QFileInfo(PresetStore::cheminFichier()).absolutePath());
    QSaveFile f(PresetStore::cheminFichier());
    if (!f.open(QIODevice::WriteOnly))
        return false;
    f.write(QJsonDocument(racine).toJson(QJsonDocument::Indented));
    return f.commit();   // écriture atomique : pas de fichier à moitié écrit
}

bool ecrireListe(TypeAppareil type, const QList<Preset> &liste)
{
    QJsonArray tableau;
    for (const Preset &p : liste) {
        QJsonArray valeurs;
        for (int v : p.valeurs)
            valeurs.append(v);
        QJsonObject o;
        o["nom"] = p.nom;
        o["valeurs"] = valeurs;
        tableau.append(o);
    }
    QJsonObject racine = lireFichier();   // on garde l'autre catégorie intacte
    racine[cleJson(type)] = tableau;
    return ecrireFichier(racine);
}

} // namespace

namespace PresetStore {

QList<CanalPreset> canaux(TypeAppareil type)
{
    if (type == TypeAppareil::Gobo) {
        return {
            { "Motifs",                1 },
            { "Couleurs",              3 },
            { "Obturateur",            0 },
            { "Rotation du motif",     2 },
            { "Position horizontale",  4 },
            { "Position verticale",    5 },
        };
    }
    return {
        { "Mode",                       0 },
        { "Rouge",                      1 },
        { "Vert",                       2 },
        { "Bleu",                       3 },
        { "Changement de couleur",      4 },
        { "Stroboscope",                5 },
        { "Fade",                       6 },
        { "Rotation moteur",            7 },
        { "Vitesse de rotation",        8 },
    };
}

int nbCanaux(TypeAppareil type)
{
    return type == TypeAppareil::Gobo ? 6 : 9;
}

QString cheminFichier()
{
    // Windows : C:/Users/<nom>/AppData/Roaming/<organisation>/<application>/presets.json
    // Linux   : ~/.local/share/<organisation>/<application>/presets.json
    return QStandardPaths::writableLocation(QStandardPaths::AppDataLocation)
           + "/presets.json";
}

QList<Preset> charger(TypeAppareil type)
{
    QList<Preset> resultat;
    const int n = nbCanaux(type);
    const QJsonArray tableau = lireFichier().value(cleJson(type)).toArray();

    for (const QJsonValue &entree : tableau) {
        const QJsonObject o = entree.toObject();
        Preset p;
        p.nom = o["nom"].toString();
        if (p.nom.isEmpty())
            continue;
        p.valeurs = QVector<int>(n, 0);
        const QJsonArray valeurs = o["valeurs"].toArray();
        for (int i = 0; i < n && i < valeurs.size(); ++i)
            p.valeurs[i] = qBound(0, valeurs[i].toInt(), 255);
        resultat.append(p);
    }
    return resultat;
}

bool enregistrer(TypeAppareil type, const Preset &preset)
{
    QList<Preset> liste = charger(type);
    bool remplace = false;
    for (Preset &p : liste) {
        if (p.nom.compare(preset.nom, Qt::CaseInsensitive) == 0) {
            p = preset;
            remplace = true;
            break;
        }
    }
    if (!remplace)
        liste.append(preset);
    return ecrireListe(type, liste);
}

bool supprimer(TypeAppareil type, const QString &nom)
{
    QList<Preset> liste = charger(type);
    for (int i = 0; i < liste.size(); ++i) {
        if (liste[i].nom == nom) {
            liste.removeAt(i);
            return ecrireListe(type, liste);
        }
    }
    return false;
}

} // namespace PresetStore

// ===========================================================================
// Fenêtre d'enregistrement
// ===========================================================================
PresetSaveDialog::PresetSaveDialog(TypeAppareil type,
                                   const QVector<int> &valeursActuelles,
                                   const QString &titreAppareil,
                                   QWidget *parent)
    : QDialog(parent), mType(type), mValeurs(valeursActuelles)
{
    setWindowTitle("Enregistrer un preset - " + titreAppareil);

    auto *layoutPrincipal = new QVBoxLayout(this);

    // Nom du preset
    auto *layoutNom = new QHBoxLayout;
    layoutNom->addWidget(new QLabel("Nom du preset :"));
    mNom = new QLineEdit;
    mNom->setPlaceholderText("ex : Ciel étoilé");
    layoutNom->addWidget(mNom);
    layoutPrincipal->addLayout(layoutNom);

    // Une ligne par canal : [x] Libellé          valeur actuelle
    auto *grille = new QGridLayout;
    int ligne = 0;
    for (const CanalPreset &c : PresetStore::canaux(type)) {
        auto *caseACocher = new QCheckBox(c.libelle);
        caseACocher->setChecked(true);              // tout coché par défaut
        mCases.append(caseACocher);

        const int valeur = (c.canal < mValeurs.size()) ? mValeurs[c.canal] : 0;
        auto *labelValeur = new QLabel(QString::number(valeur));
        labelValeur->setAlignment(Qt::AlignRight | Qt::AlignVCenter);

        grille->addWidget(caseACocher, ligne, 0);
        grille->addWidget(labelValeur, ligne, 1);
        ++ligne;
    }
    grille->setColumnStretch(0, 1);
    layoutPrincipal->addLayout(grille);

    auto *boutons = new QDialogButtonBox(QDialogButtonBox::Save | QDialogButtonBox::Cancel);
    boutons->button(QDialogButtonBox::Save)->setText("Enregistrer");
    boutons->button(QDialogButtonBox::Cancel)->setText("Annuler");
    connect(boutons, &QDialogButtonBox::accepted, this, &PresetSaveDialog::accept);
    connect(boutons, &QDialogButtonBox::rejected, this, &PresetSaveDialog::reject);
    layoutPrincipal->addWidget(boutons);
}

void PresetSaveDialog::accept()
{
    const QString nom = mNom->text().trimmed();
    if (nom.isEmpty()) {
        QMessageBox::warning(this, "Nom manquant", "Donne un nom au preset.");
        return;
    }

    // Nom déjà utilisé ?
    for (const Preset &p : PresetStore::charger(mType)) {
        if (p.nom.compare(nom, Qt::CaseInsensitive) == 0) {
            const auto rep = QMessageBox::question(
                this, "Preset existant",
                "Un preset nommé \"" + p.nom + "\" existe déjà. Le remplacer ?");
            if (rep != QMessageBox::Yes)
                return;
            break;
        }
    }

    // Case décochée => valeur 0
    Preset preset;
    preset.nom = nom;
    preset.valeurs = QVector<int>(PresetStore::nbCanaux(mType), 0);

    const QList<CanalPreset> canaux = PresetStore::canaux(mType);
    for (int i = 0; i < canaux.size(); ++i) {
        if (mCases[i]->isChecked() && canaux[i].canal < mValeurs.size())
            preset.valeurs[canaux[i].canal] = mValeurs[canaux[i].canal];
    }

    if (!PresetStore::enregistrer(mType, preset)) {
        QMessageBox::critical(this, "Erreur",
                              "Impossible d'écrire le fichier :\n" + PresetStore::cheminFichier());
        return;
    }
    QDialog::accept();
}

// ===========================================================================
// Fenêtre de liste
// ===========================================================================
PresetListDialog::PresetListDialog(TypeAppareil type, const QString &titreAppareil,
                                   QWidget *parent)
    : QDialog(parent), mType(type)
{
    setWindowTitle("Presets - " + titreAppareil);
    resize(320, 360);

    auto *layoutPrincipal = new QVBoxLayout(this);

    mListe = new QListWidget;
    layoutPrincipal->addWidget(mListe);

    auto *layoutBoutons = new QHBoxLayout;
    mBtnAppliquer = new QPushButton("Appliquer");
    mBtnSupprimer = new QPushButton("Supprimer");
    auto *btnFermer = new QPushButton("Fermer");
    layoutBoutons->addWidget(mBtnAppliquer);
    layoutBoutons->addWidget(mBtnSupprimer);
    layoutBoutons->addStretch();
    layoutBoutons->addWidget(btnFermer);
    layoutPrincipal->addLayout(layoutBoutons);

    connect(mBtnAppliquer, &QPushButton::clicked, this, &PresetListDialog::appliquer);
    connect(mBtnSupprimer, &QPushButton::clicked, this, &PresetListDialog::supprimer);
    connect(btnFermer, &QPushButton::clicked, this, &QDialog::accept);
    connect(mListe, &QListWidget::itemSelectionChanged, this, &PresetListDialog::majBoutons);
    connect(mListe, &QListWidget::itemDoubleClicked, this, &PresetListDialog::appliquer);

    remplir();
}

void PresetListDialog::remplir()
{
    mListe->clear();
    mPresets = PresetStore::charger(mType);
    for (const Preset &p : mPresets)
        mListe->addItem(p.nom);
    majBoutons();
}

void PresetListDialog::majBoutons()
{
    const bool selection = mListe->currentRow() >= 0;
    mBtnAppliquer->setEnabled(selection);
    mBtnSupprimer->setEnabled(selection);
}

void PresetListDialog::appliquer()
{
    const int i = mListe->currentRow();
    if (i < 0 || i >= mPresets.size())
        return;
    emit appliquerDemande(mPresets[i].valeurs);   // la fenêtre reste ouverte
}

void PresetListDialog::supprimer()
{
    const int i = mListe->currentRow();
    if (i < 0 || i >= mPresets.size())
        return;

    const QString nom = mPresets[i].nom;
    const auto rep = QMessageBox::question(this, "Supprimer",
                                           "Supprimer le preset \"" + nom + "\" ?");
    if (rep != QMessageBox::Yes)
        return;

    if (!PresetStore::supprimer(mType, nom))
        QMessageBox::critical(this, "Erreur", "Suppression impossible.");
    remplir();
}
