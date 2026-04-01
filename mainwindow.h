#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSqlQueryModel>
#include <QSortFilterProxyModel>
#include <QTimer>
#include <QLineEdit>
#include <QPushButton>
#include <QLabel>
#include <QProgressBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFrame>
#include <QNetworkAccessManager>
#include <QNetworkReply>
#include <QJsonDocument>
#include <QJsonObject>
#include <QRegularExpression>
#include <QDialog>
#include <QPainter>
#include <QPainterPath>
#include <QPropertyAnimation>
#include "employe.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void ajouterEmploye();
    void modifierEmploye();
    void supprimerEmploye();
    void consulterEmploye();
    void rechercherEmploye();
    void trierEmployes();
    void exporterEmployes();
    void afficherStatistiques();
    void onTableClicked(const QModelIndex &index);
    void clearForm();
    void tenterConnexion();
    void toggleLoginPassword(bool checked);
    void onLoginPasswordChanged(const QString &pwd);
    void ouvrirForgotMdp();
    void deconnecter();

private:
    Ui::MainWindow        *ui;
    QSqlQueryModel        *model;
    QSortFilterProxyModel *searchModel;
    Employe               *employe;

    // Widgets login
    QLineEdit    *loginEdit;
    QLineEdit    *loginMdpEdit;
    QPushButton  *loginBtn;
    QPushButton  *loginEyeBtn;
    QLabel       *loginErrorLabel;
    int           tentatives;

    // Jauge force mdp
    QProgressBar *strengthBar;
    QLabel       *strengthLabel;

    // Météo
    QLabel       *weatherLabel;

    // Tri courant
    QString currentOrderCol;
    QString currentOrderDir;

    // Variables de session
    int           currentUserId;
    QString       currentUserName;
    QString       currentUserRole;
    QLabel        *userInfoLabel;
    QPushButton   *deconnexionBtn;

    // Helpers
    void    fetchWeather();
    QString weatherIcon(int wmoCode);
    QString weatherDesc(int wmoCode);
    QString windBeaufort(double knots);
    QString windDirArrow(int degrees);
    void    setupModels();
    void    loadRoles();
    void    refreshTable();
    void    setupLoginPage();
    void    showForgotPasswordDialog();
    void    setupUserInfoBar();
    void    updatePermissions();
    bool    hasPermission(int requiredRole);
    void    updateUserInfoDisplay();
};

#endif // MAINWINDOW_H
