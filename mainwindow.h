#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSet>
#include <QMap>
#include "dmx.h"
#include "presets.h"
#include "joystick.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class InputManager;
class DeviceController;
class QProgressBar;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:

    void on_btnRond_clicked();
    void on_btnDonut_clicked();
    void on_btnCerclePoints_clicked();
    void on_btnBarre_clicked();
    void on_btnBen10_clicked();
    void on_btn4Points_clicked();
    void on_btnTriangle_clicked();
    void on_btnSpirale_clicked();

    void on_btnVioletUV_clicked();
    void on_btnViolet_clicked();
    void on_btnRose_clicked();
    void on_btnBleu_clicked();
    void on_btnVert_clicked();
    void on_btnOrange_clicked();
    void on_btnMandarine_clicked();
    void on_btnJaune_clicked();
    void on_btnBlanc_clicked();
    void on_btnMenthe_clicked();

    void on_btnOptOuvert_clicked();
    void on_btnOptFermer_clicked();
    void on_slideVStrob_sliderMoved(int position);
    void on_sliderPosOpt_sliderMoved(int position);
    void on_sliderVGS_sliderMoved(int position);
    void on_sliderVRMG_sliderMoved(int position);
    void on_sliderVRMD_sliderMoved(int position);
    void on_btnMouvArret_clicked();

    void on_sliderV_sliderMoved(int position);
    void on_sliderPosH_sliderMoved(int position);

    void on_actionAdresse_IP_triggered();
    void setBaseAdr(QString adr);

    void setChannelDepartGobo1(int channel);
    void on_actionCanal_de_d_part_Gobo_1_triggered();

    void on_btCiel_clicked();

    void on_sliderChangeMotif_valueChanged(int value);
    void on_sliderChangeColor_valueChanged(int value);


    void on_btnRond_2_clicked();
    void on_btnDonut_2_clicked();
    void on_btnCerclePoints_2_clicked();
    void on_btnBarre_2_clicked();
    void on_btnBen10_2_clicked();
    void on_btn4Points_2_clicked();
    void on_btnTriangle_2_clicked();
    void on_btnSpirale_2_clicked();

    void on_btnVioletUV_2_clicked();
    void on_btnViolet_2_clicked();
    void on_btnRose_2_clicked();
    void on_btnBleu_2_clicked();
    void on_btnVert_2_clicked();
    void on_btnOrange_2_clicked();
    void on_btnMandarine_2_clicked();
    void on_btnJaune_2_clicked();
    void on_btnBlanc_2_clicked();
    void on_btnMenthe_2_clicked();

    void on_btnOptOuvert_2_clicked();
    void on_btnOptFermer_2_clicked();
    void on_slideVStrob_2_sliderMoved(int position);
    void on_sliderPosOpt_2_sliderMoved(int position);
    void on_sliderVGS_2_sliderMoved(int position);
    void on_sliderVRMG_2_sliderMoved(int position);
    void on_sliderVRMD_2_sliderMoved(int position);
    void on_btnMouvArret_2_clicked();

    void on_sliderV_2_sliderMoved(int position);
    void on_sliderPosH_2_sliderMoved(int position);

    void setChannelDepartGobo2(int channel);
    void on_actionCanal_de_d_part_Gobo_2_triggered();

    void on_btCiel_2_clicked();

    void on_sliderChangeMotif_2_valueChanged(int value);
    void on_sliderChangeColor_2_valueChanged(int value);

    void setChannelDepartBD(int channel);
    void on_actionCanal_de_d_part_Boule_disco_triggered();

    void on_btnEteint_clicked();
    void on_btnCtrlSon_clicked();
    void on_btnAutoMode_clicked();
    void on_btnDMX_clicked();

    void on_sliderRouge_valueChanged(int value);
    void on_sliderVert_valueChanged(int value);
    void on_sliderBleu_valueChanged(int value);

    void on_btnStrobOff_clicked();
    void on_btnStrobAuto_clicked();
    void on_btnSCS_clicked();

    void on_btnFadeOff_clicked();
    void on_btnFadeAuto_clicked();
    void on_btnSCF_clicked();

    void on_btnNoRotation_clicked();
    void on_btnNoRotation_2_clicked();

    void on_horizontalSlider_valueChanged(int value);
    void on_sliderColorSelection_valueChanged(int value);
    void on_sliderColorChange1_valueChanged(int value);
    void on_sliderColorChange2_valueChanged(int value);
    void on_sliderColorChange3_valueChanged(int value);
    void on_sliderSCCC1_valueChanged(int value);
    void on_sliderSCCC2_valueChanged(int value);
    void on_sliderSCCC3_valueChanged(int value);

    void on_actionEnregistrer_nouveau_triggered();
    void on_btnReset_clicked();
    void on_btnReset_2_clicked();

    // presets
    void on_actionListe_triggered();
    void on_actionEnregistrer_nouveau_2_triggered();
    void on_actionListe_2_triggered();
    void on_actionEnregister_nouveau_triggered();
    void on_actionListe_3_triggered();
    void appliquerGobo1(const QVector<int> &valeurs);
    void appliquerGobo2(const QVector<int> &valeurs);
    void appliquerBD(const QVector<int> &valeurs);

    //joystick
    void updateAxis(int index, double value, bool initial);

    void on_checkBoxJoystickG1_stateChanged(int arg1);

    void on_checkBoxJoystickG2_stateChanged(int arg1);

    void on_actionGobos_brid_s_triggered();

    void on_actionGobos_d_brid_s_triggered();

    void on_actionBois_triggered();

    void on_actionClair_triggered();

    void on_actionBleu_triggered();

private:
    Ui::MainWindow *ui;
    Dmx mDMX;
    Joystick js;

    int channelDepG1 = 0;
    int channelDepG2 = 0;
    int channelDepBD = 0;

    // dernières valeurs envoyées à chaque machine (index = canal DMX relatif)
    QVector<int> etatG1 = QVector<int>(6, 0);
    QVector<int> etatG2 = QVector<int>(6, 0);
    QVector<int> etatBD = QVector<int>(9, 0);

    void setValG1(int canal, int valeur);
    void setValG2(int canal, int valeur);
    void setValBD(int canal, int valeur);

    bool mJoystickGobo1 = 0;
    bool mJoystickGobo2 = 0;

    int mValPosH = 270;
    int mValPosV = 127;
    int mValPosH_2 = 270;
    int mValPosV_2 = 127;

    //bridé
    int mValMaxBrideV = 170;
    int mValMinBrideV = 85;
    //débridé
    int mValMaxDebrideV = 255;
    int mValMinDebrideV = 0;
    //multiplicateur pour mouvement gobos
    int mValMidV = 42; //mauvais non


};
#endif // MAINWINDOW_H
