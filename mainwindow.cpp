#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QInputDialog>
#include <QDialog>
#include <cstdlib>

const char* IPArtNetGateway = "0.0.0.0";

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    mDMX.init(IPArtNetGateway);
    mDMX.setBase(0);
    setWindowTitle("Console DMX");


    mDMX.setBase(channelDepG1);
    setValG1(0,250);
    setValG1(1,0);
    setValG1(2,130);
    setValG1(3,0);
    setValG1(4,270);
    setValG1(5,127);
    mDMX.sendFrame();


    mDMX.setBase(channelDepG2);
    setValG2(0,250);
    setValG2(1,0);
    setValG2(2,130);
    setValG2(3,0);
    setValG2(4,270);
    setValG2(5,127);
    mDMX.sendFrame();

    //mouvement vertical des gobos bridés dès le début
    ui->sliderV->setMaximum(mValMaxBrideV);
    ui->sliderV->setMinimum(mValMinBrideV);
    ui->sliderV_2->setMaximum(mValMaxBrideV);
    ui->sliderV_2->setMinimum(mValMinBrideV);


    // Ouvre le joystick. Sans argument, c'est "/dev/input/js0" (premier joystick branché).
    // Si ça échoue (joystick absent), open() renvoie false, mais ici le résultat n'est pas vérifié.
    js.open();

    // ★ BRANCHEMENT JOYSTICK -> SLIDER (1/2) ★
    // Connexion signal/slot de Qt : chaque fois que le joystick détecte un
    // mouvement d'axe, il émet le signal Joystick::axisChanged(...), et Qt appelle
    // automatiquement la fonction MainWindow::updateAxis(...) ci-dessous.
    connect(&js, &Joystick::axisChanged, this, &MainWindow::updateAxis);

    ui->menubar->setNativeMenuBar(false);   // force le menu DANS la fenêtre

    this->setStyleSheet(
        "QMainWindow { background-color: rgb(119,118,123); }"
        "QLabel { background: transparent; color: white; }"
        "QMenuBar { background-color: #2c2f33; color: white; }"
        "QMenuBar::item:selected { background-color: #007acc; }"
        "QMenu { background-color: #2c2f33; color: white; }"
        "QMenu::item:selected { background-color: #007acc; }"
        "QCheckBox { color: white; }"
        );

    ui->centralwidget->setStyleSheet(
        "QWidget#centralwidget {"
        "   border-image: url(:/img/res/Texture_Bois.jpeg) 0 0 0 0 stretch stretch;"
        "}"
        );

    ui->Zone_HG->setStyleSheet(
        "QFrame#Zone_HG {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_HD->setStyleSheet(
        "QFrame#Zone_HD {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_Bas->setStyleSheet(
        "QFrame#Zone_Bas {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );



    QString styleSliderDMX =
        "QSlider::groove:vertical {"
        "   background: #141517;"
        "   width: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid #000000;"
        "}"
        "QSlider::handle:vertical {"
        "   background-color: #7a7e85;"
        "   border: 2px solid #1a1c1e;"
        "   height: 16px;"
        "   margin: 0 -10px;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:vertical:hover {"
        "   background-color: #9ba0a8;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::add-page:vertical {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}"
        "QSlider::groove:horizontal {"
        "   background: #141517;"
        "   height: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid #000000;"
        "}"
        "QSlider::handle:horizontal {"
        "   background-color: #7a7e85;"
        "   border: 2px solid #1a1c1e;"
        "   width: 16px;"
        "   margin: -10px 0;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:horizontal:hover {"
        "   background-color: #9ba0a8;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::sub-page:horizontal {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}";

    ui->Zone_HG->setStyleSheet(ui->Zone_HG->styleSheet() + styleSliderDMX);
    ui->Zone_HD->setStyleSheet(ui->Zone_HD->styleSheet() + styleSliderDMX);
    ui->Zone_Bas->setStyleSheet(ui->Zone_Bas->styleSheet() + styleSliderDMX);

}

MainWindow::~MainWindow()
{
    delete ui;
}

//setup ip
void MainWindow::setBaseAdr(QString adr){
    ui -> label_IPG1-> setText(adr);
    mDMX.init(adr);

}
void MainWindow::on_actionAdresse_IP_triggered()
{
    QInputDialog dialog;
    dialog.setInputMode(QInputDialog::TextInput);
    dialog.setLabelText("Adresse IP :");
    if (dialog.exec()) {
        QString ad = dialog.textValue();
        setBaseAdr(ad);
    }
}

//début gobo 1

//boutons motifs
void MainWindow::on_btnRond_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,10); //motif rond
    mDMX.sendFrame();
}
void MainWindow::on_btnDonut_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,20); //motif donut 3d
    mDMX.sendFrame();
}
void MainWindow::on_btnCerclePoints_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,40); //motif cercle point
    mDMX.sendFrame();
}
void MainWindow::on_btnBarre_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,50); //motif barre
    mDMX.sendFrame();
}
void MainWindow::on_btnBen10_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,70); //motif ben10
    mDMX.sendFrame();
}
void MainWindow::on_btn4Points_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,90); //motif 4 points
    mDMX.sendFrame();
}
void MainWindow::on_btnTriangle_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,100); //motif triangle
    mDMX.sendFrame();
}
void MainWindow::on_btnSpirale_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(1,120); //motif spirale
    mDMX.sendFrame();
}
void MainWindow::on_sliderChangeMotif_valueChanged(int value)
{
    mDMX.setBase(channelDepG1);
    setValG1(1,value); //rotation motifs
    mDMX.sendFrame();
}

//boutons pour la couleur
void MainWindow::on_btnVioletUV_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,60);
    mDMX.sendFrame();
}
void MainWindow::on_btnViolet_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,95);
    mDMX.sendFrame();
}
void MainWindow::on_btnRose_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,80);
    mDMX.sendFrame();
}
void MainWindow::on_btnBleu_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,20);
    mDMX.sendFrame();
}
void MainWindow::on_btnVert_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,45);
    mDMX.sendFrame();
}
void MainWindow::on_btnOrange_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,70);
    mDMX.sendFrame();
}
void MainWindow::on_btnMandarine_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,110);
    mDMX.sendFrame();
}
void MainWindow::on_btnJaune_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,30);
    mDMX.sendFrame();
}
void MainWindow::on_btnBlanc_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,05);
    mDMX.sendFrame();
}
void MainWindow::on_btnMenthe_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(3,125);
    mDMX.sendFrame();
}
void MainWindow::on_sliderChangeColor_valueChanged(int value)
{
    mDMX.setBase(channelDepG1);
    setValG1(3,value);
    mDMX.sendFrame();
}

//opturateur
void MainWindow::on_btnOptOuvert_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(0,250);
    mDMX.sendFrame();
}
void MainWindow::on_btnOptFermer_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(0,0);
    mDMX.sendFrame();
}
void MainWindow::on_slideVStrob_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(0,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderPosOpt_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(0,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderVGS_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(0,position);
    mDMX.sendFrame();
}

//rotation motif
void MainWindow::on_sliderVRMG_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(2,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderVRMD_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(2,position);
    mDMX.sendFrame();
}
void MainWindow::on_btnMouvArret_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(2,125);
    mDMX.sendFrame();
}

//Position gobo
void MainWindow::on_sliderV_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(5,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderPosH_sliderMoved(int position)
{
    mDMX.setBase(channelDepG1);
    setValG1(4,position);
    mDMX.sendFrame();
}

//choix du canal pour le gobo1
void MainWindow::setChannelDepartGobo1(int channel){
    channelDepG1 = channel;
    mDMX.setBase(channelDepG1);
    ui->lcdCG1->display(channel);
}

void MainWindow::on_actionCanal_de_d_part_Gobo_1_triggered()
{
    QInputDialog dialog;
    dialog.setInputMode(QInputDialog::IntInput);
    dialog.setLabelText("Canal de départ :");
    if (dialog.exec()) {
        int channel = dialog.intValue();
        setChannelDepartGobo1(channel);
    }

}

void MainWindow::on_btCiel_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(0,250);
    setValG1(1,0);
    setValG1(2,130);
    setValG1(3,0);
    setValG1(4,0);
    setValG1(5,135);
    mDMX.sendFrame();
}




//fin gobo 1

//début gobo 2

//boutons motifs
void MainWindow::on_btnRond_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,10); //motif rond
    mDMX.sendFrame();
}
void MainWindow::on_btnDonut_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,20); //motif donut 3d
    mDMX.sendFrame();
}
void MainWindow::on_btnCerclePoints_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,40); //motif cercle point
    mDMX.sendFrame();
}
void MainWindow::on_btnBarre_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,50); //motif barre
    mDMX.sendFrame();
}
void MainWindow::on_btnBen10_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,70); //motif ben10
    mDMX.sendFrame();
}
void MainWindow::on_btn4Points_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,90); //motif 4 points
    mDMX.sendFrame();
}
void MainWindow::on_btnTriangle_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,100); //motif triangle
    mDMX.sendFrame();
}
void MainWindow::on_btnSpirale_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(1,120); //motif spirale
    mDMX.sendFrame();
}
void MainWindow::on_sliderChangeMotif_2_valueChanged(int value)
{
    mDMX.setBase(channelDepG2);
    setValG2(1,value); //rotation motifs
    mDMX.sendFrame();
}

//boutons pour la couleur
void MainWindow::on_btnVioletUV_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,60);
    mDMX.sendFrame();
}
void MainWindow::on_btnViolet_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,95);
    mDMX.sendFrame();
}
void MainWindow::on_btnRose_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,80);
    mDMX.sendFrame();
}
void MainWindow::on_btnBleu_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,20);
    mDMX.sendFrame();
}
void MainWindow::on_btnVert_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,45);
    mDMX.sendFrame();
}
void MainWindow::on_btnOrange_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,70);
    mDMX.sendFrame();
}
void MainWindow::on_btnMandarine_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,110);
    mDMX.sendFrame();
}
void MainWindow::on_btnJaune_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,30);
    mDMX.sendFrame();
}
void MainWindow::on_btnBlanc_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,05);
    mDMX.sendFrame();
}
void MainWindow::on_btnMenthe_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(3,125);
    mDMX.sendFrame();
}
void MainWindow::on_sliderChangeColor_2_valueChanged(int value)
{
    mDMX.setBase(channelDepG2);
    setValG2(3,value);
    mDMX.sendFrame();
}

//opturateur
void MainWindow::on_btnOptOuvert_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(0,250);
    mDMX.sendFrame();
}
void MainWindow::on_btnOptFermer_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(0,0);
    mDMX.sendFrame();
}
void MainWindow::on_slideVStrob_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(0,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderPosOpt_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(0,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderVGS_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(0,position);
    mDMX.sendFrame();
}

//rotation motif
void MainWindow::on_sliderVRMG_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(2,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderVRMD_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(2,position);
    mDMX.sendFrame();
}
void MainWindow::on_btnMouvArret_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(2,125);
    mDMX.sendFrame();
}

//Position gobo
void MainWindow::on_sliderV_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(5,position);
    mDMX.sendFrame();
}
void MainWindow::on_sliderPosH_2_sliderMoved(int position)
{
    mDMX.setBase(channelDepG2);
    setValG2(4,position);
    mDMX.sendFrame();
}

//choix du canal pour le gobo2
void MainWindow::setChannelDepartGobo2(int channel){
    channelDepG2 = channel;
    mDMX.setBase(channelDepG2);
    ui->lcdCG1_2->display(channel);
}

void MainWindow::on_actionCanal_de_d_part_Gobo_2_triggered()
{
    QInputDialog dialog;
    dialog.setInputMode(QInputDialog::IntInput);
    dialog.setLabelText("Canal de départ :");
    if (dialog.exec()) {
        int channel = dialog.intValue();
        setChannelDepartGobo2(channel);
    }

}

void MainWindow::on_btCiel_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(0,250);
    setValG2(1,0);
    setValG2(2,130);
    setValG2(3,0);
    setValG2(4,0);
    setValG2(5,135);
    mDMX.sendFrame();
}

//fin gobo 2


//reset gobo 1
void MainWindow::on_btnReset_clicked()
{
    mDMX.setBase(channelDepG1);
    setValG1(0,0);
    setValG1(1,0);
    setValG1(2,0);
    setValG1(3,0);
    setValG1(4,0);
    setValG1(5,0);
    mDMX.sendFrame();
}

//reset gobo 2
void MainWindow::on_btnReset_2_clicked()
{
    mDMX.setBase(channelDepG2);
    setValG2(0,0);
    setValG2(1,0);
    setValG2(2,0);
    setValG2(3,0);
    setValG2(4,0);
    setValG2(5,0);
    mDMX.sendFrame();
}


//Début boule disco

//choix du canal pour le boule disco
void MainWindow::setChannelDepartBD(int channel){
    channelDepBD = channel;
    mDMX.setBase(channelDepBD);
    ui->lcdCG1_3->display(channel);
}

void MainWindow::on_actionCanal_de_d_part_Boule_disco_triggered()
{
    QInputDialog dialog;
    dialog.setInputMode(QInputDialog::IntInput);
    dialog.setLabelText("Canal de départ :");
    if (dialog.exec()) {
        int channel = dialog.intValue();
        setChannelDepartBD(channel);
    }

}

//choix mode
void MainWindow::on_btnEteint_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(0,0);
    mDMX.sendFrame();
}
void MainWindow::on_btnCtrlSon_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(0,80);
    mDMX.sendFrame();
}
void MainWindow::on_btnAutoMode_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(0,150);
    mDMX.sendFrame();
}
void MainWindow::on_btnDMX_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(0,230);
    mDMX.sendFrame();
}

//controle des couleurs
//rouge
void MainWindow::on_sliderRouge_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(1,value);
    mDMX.sendFrame();
}
//green
void MainWindow::on_sliderVert_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(2,value);
    mDMX.sendFrame();
}
//bleu
void MainWindow::on_sliderBleu_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(3,value);
    mDMX.sendFrame();
}

//led effects

//strobe
void MainWindow::on_btnStrobOff_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(5,0);
    mDMX.sendFrame();
}
void MainWindow::on_btnStrobAuto_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(5,100);
    mDMX.sendFrame();
}
void MainWindow::on_btnSCS_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(5,220);
    mDMX.sendFrame();
}

//fade
void MainWindow::on_btnFadeOff_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(6,0);
    mDMX.sendFrame();
}
void MainWindow::on_btnFadeAuto_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(6,200);
    mDMX.sendFrame();
}
void MainWindow::on_btnSCF_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(6,240);
    mDMX.sendFrame();
}

//Rotation moteur
void MainWindow::on_btnNoRotation_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(7,0);
    mDMX.sendFrame();
}
void MainWindow::on_btnNoRotation_2_clicked()
{
    mDMX.setBase(channelDepBD);
    setValBD(7,200);
    mDMX.sendFrame();
}
//rotation speed
void MainWindow::on_horizontalSlider_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(8,value);
    mDMX.sendFrame();
}

//led effects

void MainWindow::on_sliderColorSelection_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderColorChange1_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderColorChange2_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderColorChange3_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderSCCC1_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderSCCC2_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}
void MainWindow::on_sliderSCCC3_valueChanged(int value)
{
    mDMX.setBase(channelDepBD);
    setValBD(4,value);
    mDMX.sendFrame();
}

//mémorisation des valeurs envoyées (sert à enregistrer les presets)
void MainWindow::setValG1(int canal, int valeur)
{
    if (canal >= 0 && canal < etatG1.size()) etatG1[canal] = valeur;
    mDMX.setValue(canal, valeur);
}
void MainWindow::setValG2(int canal, int valeur)
{
    if (canal >= 0 && canal < etatG2.size()) etatG2[canal] = valeur;
    mDMX.setValue(canal, valeur);
}
void MainWindow::setValBD(int canal, int valeur)
{
    if (canal >= 0 && canal < etatBD.size()) etatBD[canal] = valeur;
    mDMX.setValue(canal, valeur);
}

//application d'un preset à une machine
void MainWindow::appliquerGobo1(const QVector<int> &valeurs)
{
    mDMX.setBase(channelDepG1);
    for (int i = 0; i < valeurs.size(); ++i) setValG1(i, valeurs[i]);
    mDMX.sendFrame();
}
void MainWindow::appliquerGobo2(const QVector<int> &valeurs)
{
    mDMX.setBase(channelDepG2);
    for (int i = 0; i < valeurs.size(); ++i) setValG2(i, valeurs[i]);
    mDMX.sendFrame();
}
void MainWindow::appliquerBD(const QVector<int> &valeurs)
{
    mDMX.setBase(channelDepBD);
    for (int i = 0; i < valeurs.size(); ++i) setValBD(i, valeurs[i]);
    mDMX.sendFrame();
}

//gestion des presets
//gobo 1
void MainWindow::on_actionEnregistrer_nouveau_triggered()
{
    PresetSaveDialog dialog(TypeAppareil::Gobo, etatG1, "Gobo 1", this);
    dialog.exec();
}
void MainWindow::on_actionListe_triggered()
{
    PresetListDialog dialog(TypeAppareil::Gobo, "Gobo 1", this);
    connect(&dialog, &PresetListDialog::appliquerDemande, this, &MainWindow::appliquerGobo1);
    dialog.exec();
}

//gobo 2
void MainWindow::on_actionEnregistrer_nouveau_2_triggered()
{
    PresetSaveDialog dialog(TypeAppareil::Gobo, etatG2, "Gobo 2", this);
    dialog.exec();
}
void MainWindow::on_actionListe_2_triggered()
{
    PresetListDialog dialog(TypeAppareil::Gobo, "Gobo 2", this);
    connect(&dialog, &PresetListDialog::appliquerDemande, this, &MainWindow::appliquerGobo2);
    dialog.exec();
}

//boule disco
void MainWindow::on_actionEnregister_nouveau_triggered()
{
    PresetSaveDialog dialog(TypeAppareil::BouleDisco, etatBD, "Boule disco", this);
    dialog.exec();
}
void MainWindow::on_actionListe_3_triggered()
{
    PresetListDialog dialog(TypeAppareil::BouleDisco, "Boule disco", this);
    connect(&dialog, &PresetListDialog::appliquerDemande, this, &MainWindow::appliquerBD);
    dialog.exec();
}


// ★ BRANCHEMENT JOYSTICK -> SLIDER (2/2) : C'EST ICI QUE LE SLIDER BOUGE ★
// Cette fonction est appelée à chaque mouvement d'un axe du joystick.
//   index   : numéro de l'axe qui a bougé (0 = premier axe, 1 = deuxième...)
//   value   : position de l'axe, entre -1.0 (butée d'un côté) et +1.0 (butée opposée)
//   initial : true si c'est juste l'état de départ envoyé à l'ouverture (ici ignoré)
void MainWindow::updateAxis(int index, double value, bool initial) {
    // On ne s'intéresse qu'à l'axe 0 (souvent le manche en tangage ou en roulis selon le joystick).
    // value*100 convertit [-1.0 ; 1.0] en [-100 ; 100], qui devient la position du slider.
    // Remarque : pour que ça marche bien, le slider doit avoir minimum = -100 et maximum = 100
    // dans Qt Designer (mainwindow.ui). Le double est converti en int automatiquement.
    if((mJoystickGobo1==1 )&(mJoystickGobo2==1)){
        int ecartCanaux=std::abs(channelDepG1-channelDepG2);
        if(channelDepG1<channelDepG2){
            if(mJoystickGobo1==1){
                if (index==0){
                    int A=mValPosH +(value*270);
                    ui->sliderPosH->setSliderPosition(A);
                    mDMX.setBase(channelDepG1);
                    mDMX.setValue(4,A);
                    mDMX.sendFrame();
                }
                if (index==1){
                    int B=mValPosV+(value*mValMidV);
                    ui->sliderV->setSliderPosition(B);
                    mDMX.setBase(channelDepG1);
                    mDMX.setValue(5,B);
                    mDMX.sendFrame();
                }
            }
            if(mJoystickGobo2==1){
                if (index==0){
                    int A=mValPosH_2 +(value*270);
                    ui->sliderPosH_2->setSliderPosition(A);
                    mDMX.setBase(channelDepG1);
                    mDMX.setValue(ecartCanaux+4,A);
                    mDMX.sendFrame();
                }
                if (index==1){
                    int B=mValPosV_2+(value*mValMidV);
                    ui->sliderV_2->setSliderPosition(B);
                    mDMX.setBase(channelDepG1);
                    mDMX.setValue(ecartCanaux+5,B);
                    mDMX.sendFrame();
                }
            }
        }else{
            if(mJoystickGobo1==1){
                if (index==0){
                    int A=mValPosH+(value*270);
                    ui->sliderPosH->setSliderPosition(A);
                    mDMX.setBase(channelDepG2);
                    mDMX.setValue(ecartCanaux+4,A);
                    mDMX.sendFrame();
                }
                if (index==1){
                    int B=mValPosV+(value*mValMidV);
                    ui->sliderV->setSliderPosition(B);
                    mDMX.setBase(channelDepG2);
                    mDMX.setValue(ecartCanaux+5,B);
                    mDMX.sendFrame();
                }
            }
            if(mJoystickGobo2==1){
                if (index==0){
                    int A=mValPosH_2+(value*270);
                    ui->sliderPosH_2->setSliderPosition(A);
                    mDMX.setBase(channelDepG2);
                    mDMX.setValue(4,A);
                    mDMX.sendFrame();
                }
                if (index==1){
                    int B=mValPosV_2+(value*mValMidV);
                    ui->sliderV_2->setSliderPosition(B);
                    mDMX.setBase(channelDepG2);
                    mDMX.setValue(5,B);
                    mDMX.sendFrame();
                }
            }
        }
    }else{
        if(mJoystickGobo1==1){
            if (index==0){
                int A=mValPosH+(value*270);
                ui->sliderPosH->setSliderPosition(A);
                mDMX.setBase(channelDepG1);
                mDMX.setValue(4,A);
                mDMX.sendFrame();
            }
            if (index==1){
                int B=mValPosV+(value*mValMidV);
                ui->sliderV->setSliderPosition(B);
                mDMX.setBase(channelDepG1);
                mDMX.setValue(5,B);
                mDMX.sendFrame();
            }
        }
        if(mJoystickGobo2==1){
            if (index==0){
                int A=mValPosH_2+(value*270);
                ui->sliderPosH_2->setSliderPosition(A);
                mDMX.setBase(channelDepG2);
                mDMX.setValue(4,A);
                mDMX.sendFrame();
            }
            if (index==1){
                int B=mValPosV_2+(value*mValMidV);
                ui->sliderV_2->setSliderPosition(B);
                mDMX.setBase(channelDepG2);
                mDMX.setValue(5,B);
                mDMX.sendFrame();
            }
        }
    }


}

//activer ou désactiver mouvement gobo par joystick
void MainWindow::on_checkBoxJoystickG1_stateChanged(int arg1)
{
    mJoystickGobo1=arg1;
    if(arg1==1){
        mValPosH=270;
        mValPosV=127;
    }
}
void MainWindow::on_checkBoxJoystickG2_stateChanged(int arg1)
{
    mJoystickGobo2=arg1;
    if(arg1==1){
        mValPosH_2=270;
        mValPosV_2=127;
    }
}


void MainWindow::on_actionGobos_brid_s_triggered()
{
    ui->sliderV->setMaximum(mValMaxBrideV);
    ui->sliderV->setMinimum(mValMinBrideV);
    ui->sliderV_2->setMinimum(mValMinBrideV);
    ui->sliderV_2->setMaximum(mValMaxBrideV);
    mValMidV = 42;
}


void MainWindow::on_actionGobos_d_brid_s_triggered()
{
    ui->sliderV->setMaximum(mValMaxDebrideV);
    ui->sliderV->setMinimum(mValMinDebrideV);
    ui->sliderV_2->setMinimum(mValMinDebrideV);
    ui->sliderV_2->setMaximum(mValMaxDebrideV);
    mValMidV = 127;
}

//gestion des thêmes
void MainWindow::on_actionBois_triggered()
{
    ui->menubar->setNativeMenuBar(false);   // force le menu DANS la fenêtre

    this->setStyleSheet(
        "QMainWindow { background-color: rgb(119,118,123); }"
        "QLabel { background: transparent; color: white; }"
        "QMenuBar { background-color: #2c2f33; color: white; }"
        "QMenuBar::item:selected { background-color: #007acc; }"
        "QMenu { background-color: #2c2f33; color: white; }"
        "QMenu::item:selected { background-color: #007acc; }"
        "QCheckBox { color: white; }"
        );

    ui->centralwidget->setStyleSheet(
        "QWidget#centralwidget {"
        "   border-image: url(:/img/res/Texture_Bois.jpeg) 0 0 0 0 stretch stretch;"
        "}"
        );

    ui->Zone_HG->setStyleSheet(
        "QFrame#Zone_HG {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_HD->setStyleSheet(
        "QFrame#Zone_HD {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_Bas->setStyleSheet(
        "QFrame#Zone_Bas {"
        "   background-color: #2c2f33;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );



    QString styleSliderDMX =
        "QSlider::groove:vertical {"
        "   background: #141517;"
        "   width: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid #000000;"
        "}"
        "QSlider::handle:vertical {"
        "   background-color: #7a7e85;"
        "   border: 2px solid #1a1c1e;"
        "   height: 16px;"
        "   margin: 0 -10px;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:vertical:hover {"
        "   background-color: #9ba0a8;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::add-page:vertical {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}"
        "QSlider::groove:horizontal {"
        "   background: #141517;"
        "   height: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid #000000;"
        "}"
        "QSlider::handle:horizontal {"
        "   background-color: #7a7e85;"
        "   border: 2px solid #1a1c1e;"
        "   width: 16px;"
        "   margin: -10px 0;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:horizontal:hover {"
        "   background-color: #9ba0a8;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::sub-page:horizontal {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}";

    ui->Zone_HG->setStyleSheet(ui->Zone_HG->styleSheet() + styleSliderDMX);
    ui->Zone_HD->setStyleSheet(ui->Zone_HD->styleSheet() + styleSliderDMX);
    ui->Zone_Bas->setStyleSheet(ui->Zone_Bas->styleSheet() + styleSliderDMX);
}


void MainWindow::on_actionClair_triggered()
{
    ui->menubar->setNativeMenuBar(false);   // force le menu DANS la fenêtre

    this->setStyleSheet(
        "QMainWindow { background-color: rgb(247,247,247); }"
        "QLabel { background: transparent; color: rgb(18,18,18); }"
        "QMenuBar { background-color: #dedee3; color: rgb(18,18,18); }"
        "QMenuBar::item:selected { background-color: #007acc; }"
        "QMenu { background-color: #E3E3E3; color: rgb(18,18,18); }"
        "QMenu::item:selected { background-color: #007acc; }"
        "QCheckBox { color: rgb(18,18,18); }"
        );

    ui->centralwidget->setStyleSheet(
        "QWidget#centralwidget {"

        "}"
        );

    ui->Zone_HG->setStyleSheet(
        "QFrame#Zone_HG {"
        "   background-color: #E3E3E3;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_HD->setStyleSheet(
        "QFrame#Zone_HD {"
        "   background-color: #E3E3E3;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_Bas->setStyleSheet(
        "QFrame#Zone_Bas {"
        "   background-color: #E3E3E3;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );



    QString styleSliderDMX =
        "QSlider::groove:vertical {"
        "   background: rgb(247,247,247);"
        "   width: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid rgb(247,247,247);"
        "}"
        "QSlider::handle:vertical {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #1a1c1e;"
        "   height: 16px;"
        "   margin: 0 -10px;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:vertical:hover {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::add-page:vertical {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}"
        "QSlider::groove:horizontal {"
        "   background: rgb(247,247,247);"
        "   height: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid rgb(247,247,247);"
        "}"
        "QSlider::handle:horizontal {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #1a1c1e;"
        "   width: 16px;"
        "   margin: -10px 0;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:horizontal:hover {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::sub-page:horizontal {"
        "   background: #007acc;"
        "   border-radius: 4px;"
        "}";

    ui->Zone_HG->setStyleSheet(ui->Zone_HG->styleSheet() + styleSliderDMX);
    ui->Zone_HD->setStyleSheet(ui->Zone_HD->styleSheet() + styleSliderDMX);
    ui->Zone_Bas->setStyleSheet(ui->Zone_Bas->styleSheet() + styleSliderDMX);
}


void MainWindow::on_actionBleu_triggered()
{
    ui->menubar->setNativeMenuBar(false);   // force le menu DANS la fenêtre

    this->setStyleSheet(
        "QMainWindow { background-color: rgb(15,19,135); }"
        "QLabel { background: transparent; color: white; }"
        "QMenuBar { background-color: #3550de; color: white; }"
        "QMenuBar::item:selected { background-color: #000b40; }"
        "QMenu { background-color: #3550de; color: white; }"
        "QMenu::item:selected { background-color: #000b40; }"
        "QCheckBox { color: white; }"
        );

    ui->centralwidget->setStyleSheet(
        "QWidget#centralwidget {"

        "}"
        );

    ui->Zone_HG->setStyleSheet(
        "QFrame#Zone_HG {"
        "   background-color: #3550de;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_HD->setStyleSheet(
        "QFrame#Zone_HD {"
        "   background-color: #3550de;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    ui->Zone_Bas->setStyleSheet(
        "QFrame#Zone_Bas {"
        "   background-color: #3550de;"
        "   border-radius: 10px;"
        "   border: 2px solid #1a1c1e;"
        "}"
        );

    QString styleSliderDMX =
        "QSlider::groove:vertical {"
        "   background: rgb(247,247,247);"
        "   width: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid rgb(247,247,247);"
        "}"
        "QSlider::handle:vertical {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #1a1c1e;"
        "   height: 16px;"
        "   margin: 0 -10px;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:vertical:hover {"
        "   background-color: rgb(15,19,135);"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::add-page:vertical {"
        "   background: #ababab;"
        "   border-radius: 4px;"
        "}"
        "QSlider::groove:horizontal {"
        "   background: rgb(247,247,247);"
        "   height: 8px;"
        "   border-radius: 4px;"
        "   border: 1px solid rgb(247,247,247);"
        "}"
        "QSlider::handle:horizontal {"
        "   background-color: #f0f0f0;"
        "   border: 2px solid #1a1c1e;"
        "   width: 16px;"
        "   margin: -10px 0;"
        "   border-radius: 4px;"
        "}"
        "QSlider::handle:horizontal:hover {"
        "   background-color: rgb(15,19,135);"
        "   border: 2px solid #00aaff;"
        "}"
        "QSlider::sub-page:horizontal {"
        "   background: #ababab;"
        "   border-radius: 4px;"
        "}";

    ui->Zone_HG->setStyleSheet(ui->Zone_HG->styleSheet() + styleSliderDMX);
    ui->Zone_HD->setStyleSheet(ui->Zone_HD->styleSheet() + styleSliderDMX);
    ui->Zone_Bas->setStyleSheet(ui->Zone_Bas->styleSheet() + styleSliderDMX);
}

