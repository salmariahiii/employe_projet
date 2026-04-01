#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QApplication>
#include <QSqlQuery>
#include <QSqlError>
#include <QSqlQueryModel>
#include <QMessageBox>
#include <QIntValidator>
#include <QRegularExpressionValidator>
#include <QRegularExpression>
#include <QFileDialog>
#include <QPushButton>
#include <QTimer>
#include <QNetworkRequest>
#include <QUrl>
#include <QTextStream>
#include <QFile>
#include <QDialog>
#include <QPainter>
#include <QPainterPath>
#include <QTabWidget>
#include <QtMath>
#include <QStackedWidget>

const int ROLE_ADMIN  = 1;
const int ROLE_RH     = 2;
const int ROLE_EMPLOYE = 3;

// ═════════════════════════════════════════════════════════════════
//  CONSTRUCTEUR
// ═════════════════════════════════════════════════════════════════
MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , employe(new Employe())
    , currentOrderCol("ID_EMPLOYE")
    , currentOrderDir("ASC")
    , currentUserId(0)
    , currentUserName("")
    , currentUserRole("")
    , userInfoLabel(nullptr)
    , deconnexionBtn(nullptr)
{
    ui->setupUi(this);

    ui->tabWidget->setCurrentIndex(1);
    ui->tabWidget->setTabEnabled(0, false);

    qApp->setStyleSheet(R"(
QMainWindow { background: qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E8F4F8,stop:1 #D1E7ED); }
QWidget { font-family:"Segoe UI",Arial,sans-serif; font-size:12px; color:#25333A; }
QGroupBox { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E0F7FA,stop:1 #B2EBF2);
    border:3px solid #4DD0E1; border-radius:15px; margin-top:20px; padding:20px;
    font-weight:bold; font-size:14px; }
QGroupBox::title { subcontrol-origin:margin; subcontrol-position:top left;
    padding:8px 15px; background-color:#00ACC1; color:white; border-radius:8px; margin-left:15px; }
QLabel { color:#0D47A1; font-weight:600; font-size:13px; }
QLineEdit, QSpinBox, QDoubleSpinBox { background-color:#FFFFFF; color:#1A237E;
    border:2px solid #81D4FA; border-radius:10px; padding:10px; min-height:32px; }
QLineEdit:focus { border:3px solid #FFB74D; background-color:#FFF9E6; }
QComboBox { background-color:#FFFFFF; color:#1A237E; border:2px solid #81D4FA;
    border-radius:10px; padding:10px; min-height:32px; }
QComboBox::drop-down { border-left:2px solid #81D4FA; width:25px; }
QComboBox::down-arrow { image:none; border:5px solid transparent; border-top:6px solid #0288D1; }
QRadioButton { color:#0D47A1; font-size:14px; font-weight:600; }
QRadioButton::indicator { width:20px; height:20px; border:3px solid #81D4FA; border-radius:12px; background:white; }
QRadioButton::indicator:checked { background:qradialgradient(cx:0.5,cy:0.5,radius:0.5,
    stop:0 #0288D1,stop:0.6 #0288D1,stop:0.7 white); border:3px solid #0288D1; }
QPushButton { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #E3F2FD,stop:1 #BBDEFB);
    color:#0D47A1; border:2px solid #64B5F6; border-radius:12px; padding:12px 20px;
    font-weight:bold; font-size:13px; min-height:38px; }
QPushButton:hover { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #BBDEFB,stop:1 #90CAF9); }
QPushButton:pressed { background:#81D4FA; }
QPushButton:disabled { background:#F5F5F5; color:#BDBDBD; border-color:#E0E0E0; }
QPushButton#eyeBtn { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #29B6F6,stop:1 #0288D1);
    border:none; border-radius:13px; color:white; font-size:14px; font-weight:bold; padding:0; min-height:0; }
QPushButton#eyeBtn:hover { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #FFB74D,stop:1 #FF9800); }
QPushButton#eyeBtn:checked { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #66BB6A,stop:1 #388E3C); }
QPushButton#eyeBtn:pressed { background:#01579B; }
QTableView { background-color:#FFFFFF; border-radius:12px; border:3px solid #B3E5FC;
    gridline-color:#E1F5FE; alternate-background-color:#F1F8E9; }
QTableView::item:selected { background-color:#4FC3F7; color:white; font-weight:bold; }
QHeaderView::section { background:qlineargradient(x1:0,y1:0,x2:0,y2:1,stop:0 #0288D1,stop:1 #0277BD);
    color:white; font-weight:bold; padding:12px; }
QScrollBar:vertical { background:#E3F2FD; width:12px; }
QScrollBar::handle:vertical { background:#81D4FA; border-radius:6px; }
)");

    // Mot de passe avec œil
    ui->lineEdit_5->setEchoMode(QLineEdit::Password);
    ui->lineEdit_5->setStyleSheet(
        "QLineEdit { background-color:#FFFFFF; color:#1A237E; border:2px solid #81D4FA;"
        "  border-radius:10px; padding:10px 42px 10px 10px; min-height:32px; }"
        "QLineEdit:focus { border:3px solid #FFB74D; background-color:#FFF9E6; }"
        );

    QPushButton *eyeBtn = new QPushButton(ui->lineEdit_5);
    eyeBtn->setObjectName("eyeBtn");
    eyeBtn->setCheckable(true);
    eyeBtn->setCursor(Qt::PointingHandCursor);
    eyeBtn->setFixedSize(34, 26);
    eyeBtn->setText("◉");
    eyeBtn->setStyleSheet(
        "QPushButton#eyeBtn { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #29B6F6,stop:1 #0288D1);"
        "  border:none; border-radius:13px; color:white; font-size:14px; font-weight:bold; padding:0; min-height:0; }"
        "QPushButton#eyeBtn:hover { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #FFB74D,stop:1 #FF9800); }"
        "QPushButton#eyeBtn:checked { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #66BB6A,stop:1 #388E3C); }"
        "QPushButton#eyeBtn:pressed { background:#01579B; }"
        );

    auto positionEye = [=]() {
        int x = ui->lineEdit_5->width() - eyeBtn->width() - 6;
        int y = (ui->lineEdit_5->height() - eyeBtn->height()) / 2;
        eyeBtn->move(x, y); eyeBtn->raise();
    };
    QTimer::singleShot(0,   this, positionEye);
    QTimer::singleShot(100, this, positionEye);
    QTimer::singleShot(200, this, positionEye);
    QTimer::singleShot(300, this, positionEye);
    connect(eyeBtn, &QPushButton::toggled, this, [=](bool checked) {
        ui->lineEdit_5->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
        eyeBtn->setText(checked ? "◎" : "◉");
        positionEye();
    });

    // Validateurs
    ui->lineEdit->setValidator(new QIntValidator(1, 999999, this));

    // NUMÉRO DE LICENCE : UNIQUEMENT LETTRES MAJUSCULES ET CHIFFRES
    ui->lineEdit_3->setValidator(new QRegularExpressionValidator(
        QRegularExpression("^[A-Z0-9]{0,20}$"), this));
    ui->lineEdit_3->setPlaceholderText("Ex: MAR12345 ou LIC2024");

    ui->lineEdit_4->setValidator(new QRegularExpressionValidator(
        QRegularExpression("[A-Za-zÀ-ÿ ]+"), this));

    // Téléphone tunisien
    ui->lineEdit_2->setValidator(new QRegularExpressionValidator(
        QRegularExpression("^(\\+216)?[2-9][0-9]{7}$"), this));
    ui->lineEdit_2->setPlaceholderText("Ex: 23256057");

    // Email
    ui->lineEdit_7->setValidator(new QRegularExpressionValidator(
        QRegularExpression("^[\\w\\.\\-]+@[\\w\\-]+\\.[a-zA-Z]{2,}$"), this));
    ui->lineEdit_7->setPlaceholderText("Ex: nom@email.com");

    loadRoles();
    setupModels();

    connect(ui->pushButton_2,  &QPushButton::clicked, this, &MainWindow::ajouterEmploye);
    connect(ui->pushButton,    &QPushButton::clicked, this, &MainWindow::modifierEmploye);
    connect(ui->pushButton_3,  &QPushButton::clicked, this, &MainWindow::supprimerEmploye);
    connect(ui->pushButton_7,  &QPushButton::clicked, this, &MainWindow::consulterEmploye);
    connect(ui->pushButton_6,  &QPushButton::clicked, this, &MainWindow::rechercherEmploye);
    connect(ui->lineEdit_6,    &QLineEdit::returnPressed, this, &MainWindow::rechercherEmploye);
    connect(ui->pushButton_5,  &QPushButton::clicked, this, &MainWindow::trierEmployes);
    connect(ui->pushButton_4,  &QPushButton::clicked, this, [this]() {
        ui->lineEdit_6->clear(); refreshTable();
    });
    connect(ui->pushButton_10, &QPushButton::clicked, this, &MainWindow::exporterEmployes);
    connect(ui->pushButton_11, &QPushButton::clicked, this, &MainWindow::afficherStatistiques);
    connect(ui->tableView,     &QTableView::clicked,  this, &MainWindow::onTableClicked);

    setupLoginPage();
    setupUserInfoBar();
}

// ═════════════════════════════════════════════════════════════════
//  SETUP USER INFO BAR
// ═════════════════════════════════════════════════════════════════
void MainWindow::setupUserInfoBar()
{
    QWidget *tab0 = ui->tabWidget->widget(0);
    QVBoxLayout *mainLayout = qobject_cast<QVBoxLayout*>(tab0->layout());

    QWidget *sessionBar = new QWidget(tab0);
    sessionBar->setFixedHeight(58);
    sessionBar->setObjectName("sessionBar");
    sessionBar->setStyleSheet(R"(
        QWidget#sessionBar {
            background: white;
            border-bottom: 2px solid #B0D8E8;
        }
    )");

    QHBoxLayout *barLayout = new QHBoxLayout(sessionBar);
    barLayout->setContentsMargins(18, 0, 18, 0);
    barLayout->setSpacing(12);

    QLabel *statusDot = new QLabel("●", sessionBar);
    statusDot->setObjectName("statusDot");
    statusDot->setFixedSize(14, 14);
    statusDot->setAlignment(Qt::AlignCenter);
    statusDot->setStyleSheet("color:#43A047; font-size:14px; background:transparent;");

    QLabel *avatarLbl = new QLabel("?", sessionBar);
    avatarLbl->setObjectName("avatarLbl");
    avatarLbl->setFixedSize(40, 40);
    avatarLbl->setAlignment(Qt::AlignCenter);
    avatarLbl->setStyleSheet(R"(
        QLabel {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:1,
                stop:0 #90A4AE, stop:1 #607D8B);
            border-radius: 20px;
            font-size: 16px;
            font-weight: bold;
            color: white;
        }
    )");

    QWidget *nameBlock = new QWidget(sessionBar);
    nameBlock->setStyleSheet("background:transparent;");
    QVBoxLayout *nameLayout = new QVBoxLayout(nameBlock);
    nameLayout->setContentsMargins(0, 2, 0, 2);
    nameLayout->setSpacing(1);

    userInfoLabel = new QLabel("Non connecté", nameBlock);
    userInfoLabel->setStyleSheet(
        "color:#1A237E; font-size:13px; font-weight:bold; background:transparent;"
        );

    QLabel *roleSubLabel = new QLabel("—", nameBlock);
    roleSubLabel->setObjectName("roleSubLabel");
    roleSubLabel->setStyleSheet(
        "color:#78909C; font-size:11px; background:transparent; font-weight:normal;"
        );

    nameLayout->addWidget(userInfoLabel);
    nameLayout->addWidget(roleSubLabel);

    QLabel *roleBadge = new QLabel("", sessionBar);
    roleBadge->setObjectName("roleBadge");
    roleBadge->setFixedHeight(24);
    roleBadge->setAlignment(Qt::AlignCenter);
    roleBadge->setStyleSheet(R"(
        QLabel {
            background: #E3F2FD;
            color: #1E88E5;
            border: 1px solid #90CAF9;
            border-radius: 12px;
            padding: 0 14px;
            font-size: 11px;
            font-weight: bold;
        }
    )");

    QFrame *sep = new QFrame(sessionBar);
    sep->setFrameShape(QFrame::VLine);
    sep->setFixedWidth(1);
    sep->setStyleSheet("background:#B0D8E8;");

    deconnexionBtn = new QPushButton("⏻  Déconnexion", sessionBar);
    deconnexionBtn->setFixedHeight(34);
    deconnexionBtn->setCursor(Qt::PointingHandCursor);
    deconnexionBtn->setStyleSheet(R"(
        QPushButton {
            background: #FFEBEE;
            color: #E53935;
            border: 1px solid #FFCDD2;
            border-radius: 10px;
            padding: 0 16px;
            font-size: 12px;
            font-weight: bold;
        }
        QPushButton:hover { background: #FFCDD2; border-color: #E53935; }
        QPushButton:pressed { background: #EF9A9A; }
    )");

    barLayout->addWidget(statusDot);
    barLayout->addWidget(avatarLbl);
    barLayout->addWidget(nameBlock);
    barLayout->addWidget(roleBadge);
    barLayout->addStretch();
    barLayout->addWidget(sep);
    barLayout->addWidget(deconnexionBtn);

    if (mainLayout)
        mainLayout->insertWidget(0, sessionBar);

    connect(deconnexionBtn, &QPushButton::clicked, this, &MainWindow::deconnecter);
}

// ═════════════════════════════════════════════════════════════════
//  UPDATE USER INFO DISPLAY
// ═════════════════════════════════════════════════════════════════
void MainWindow::updateUserInfoDisplay()
{
    if (!userInfoLabel) return;

    userInfoLabel->setText(currentUserName);

    QWidget *tab0        = ui->tabWidget->widget(0);
    QLabel *roleSubLabel = tab0->findChild<QLabel*>("roleSubLabel");
    QLabel *roleBadge    = tab0->findChild<QLabel*>("roleBadge");
    QLabel *avatarLbl    = tab0->findChild<QLabel*>("avatarLbl");

    QString avatarBg, badgeBg, badgeBorder, badgeTextColor, badgeText, initiale;

    if (currentUserRole == "Administration") {
        avatarBg       = "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #E53935,stop:1 #B71C1C)";
        badgeBg        = "#FFEBEE";
        badgeBorder    = "#EF9A9A";
        badgeTextColor = "#E53935";
        badgeText      = "Administrateur";
        initiale       = currentUserName.isEmpty() ? "A" : QString(currentUserName[0]).toUpper();
    } else if (currentUserRole == "Responsable RH") {
        avatarBg       = "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #FF8C00,stop:1 #E65100)";
        badgeBg        = "#FFF3E0";
        badgeBorder    = "#FFCC80";
        badgeTextColor = "#FF8C00";
        badgeText      = "Responsable RH";
        initiale       = currentUserName.isEmpty() ? "R" : QString(currentUserName[0]).toUpper();
    } else {
        avatarBg       = "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #1E88E5,stop:1 #0D47A1)";
        badgeBg        = "#E3F2FD";
        badgeBorder    = "#90CAF9";
        badgeTextColor = "#1E88E5";
        badgeText      = currentUserRole.isEmpty() ? "Employé" : currentUserRole;
        initiale       = currentUserName.isEmpty() ? "E" : QString(currentUserName[0]).toUpper();
    }

    if (avatarLbl) {
        avatarLbl->setText(initiale);
        avatarLbl->setStyleSheet(QString(R"(
            QLabel {
                background: %1;
                border-radius: 20px;
                font-size: 16px;
                font-weight: bold;
                color: white;
            }
        )").arg(avatarBg));
    }

    if (roleSubLabel)
        roleSubLabel->setText(QString("ID %1  ·  Connecté").arg(currentUserId));

    if (roleBadge) {
        roleBadge->setText(badgeText);
        roleBadge->setStyleSheet(QString(R"(
            QLabel {
                background: %1;
                color: %2;
                border: 1px solid %3;
                border-radius: 12px;
                padding: 0 14px;
                font-size: 11px;
                font-weight: bold;
            }
        )").arg(badgeBg, badgeTextColor, badgeBorder));
    }
}

// ═════════════════════════════════════════════════════════════════
//  PERMISSIONS
// ═════════════════════════════════════════════════════════════════
bool MainWindow::hasPermission(int requiredRole)
{
    if (currentUserRole == "Administration")                          return true;
    if (currentUserRole == "Responsable RH" && requiredRole <= ROLE_RH) return true;
    if (currentUserRole == "Employé"        && requiredRole == ROLE_EMPLOYE) return true;
    return false;
}

void MainWindow::updatePermissions()
{
    bool isAdmin = (currentUserRole == "Administration");
    bool isRH    = (currentUserRole == "Responsable RH");
    bool canEdit = (isAdmin || isRH);

    ui->pushButton_2->setEnabled(canEdit);
    ui->pushButton->setEnabled(canEdit);
    ui->pushButton_3->setEnabled(isAdmin);

    ui->lineEdit->setReadOnly(!canEdit);
    ui->lineEdit_4->setReadOnly(!canEdit);
    ui->lineEdit_3->setReadOnly(!canEdit);
    ui->lineEdit_2->setReadOnly(!canEdit);
    ui->lineEdit_7->setReadOnly(!canEdit);
    ui->lineEdit_5->setReadOnly(!canEdit);
    ui->comboBox->setEnabled(canEdit);

    QString activeStyle =
        "QLineEdit { background:#FFFFFF; color:#1A237E;"
        "border:2px solid #81D4FA; border-radius:10px; padding:10px; }";
    QString lockedStyle =
        "QLineEdit { background:#F0F4F8; color:#9E9E9E;"
        "border:2px solid #CFD8DC; border-radius:10px; padding:10px; }";

    QString s = canEdit ? activeStyle : lockedStyle;
    ui->lineEdit->setStyleSheet(s);
    ui->lineEdit_4->setStyleSheet(s);
    ui->lineEdit_3->setStyleSheet(s);
    ui->lineEdit_2->setStyleSheet(s);
    ui->lineEdit_7->setStyleSheet(s);
    ui->lineEdit_5->setStyleSheet(s);

    ui->pushButton_7->setEnabled(true);
    ui->pushButton_6->setEnabled(true);
    ui->pushButton_5->setEnabled(true);
    ui->pushButton_10->setEnabled(true);
    ui->pushButton_11->setEnabled(true);
}

void MainWindow::deconnecter()
{
    currentUserId   = 0;
    currentUserName = "";
    currentUserRole = "";

    ui->tabWidget->setTabEnabled(0, false);
    ui->tabWidget->setCurrentIndex(1);

    if (loginEdit)       loginEdit->clear();
    if (loginMdpEdit)    loginMdpEdit->clear();
    if (loginErrorLabel) loginErrorLabel->setText("");
    if (strengthBar)     strengthBar->setValue(0);
    if (strengthLabel)   strengthLabel->setText("");
    if (userInfoLabel)   userInfoLabel->setText("Non connecté");
}

// ═════════════════════════════════════════════════════════════════
//  SETUP MODÈLES
// ═════════════════════════════════════════════════════════════════
void MainWindow::setupModels()
{
    model = new QSqlQueryModel(this);
    searchModel = new QSortFilterProxyModel(this);
    searchModel->setSourceModel(model);
    searchModel->setFilterCaseSensitivity(Qt::CaseInsensitive);
    searchModel->setFilterKeyColumn(-1);

    ui->tableView->setModel(searchModel);
    ui->tableView->setAlternatingRowColors(true);
    ui->tableView->horizontalHeader()->setStretchLastSection(true);
    ui->tableView->setSelectionBehavior(QAbstractItemView::SelectRows);
    ui->tableView->setEditTriggers(QAbstractItemView::NoEditTriggers);

    refreshTable();
}

void MainWindow::loadRoles()
{
    ui->comboBox->clear();
    ui->comboBox->addItem("Selectionner");
    ui->comboBox->addItem("Administration");
    ui->comboBox->addItem("Responsable RH");
    ui->comboBox->addItem("Employé");
}

void MainWindow::refreshTable()
{
    employe->rafraichirTable(model, currentOrderCol, currentOrderDir);
    ui->tableView->hideColumn(5);
    ui->tableView->resizeColumnsToContents();
}

// ═════════════════════════════════════════════════════════════════
//  TRI
// ═════════════════════════════════════════════════════════════════
void MainWindow::trierEmployes()
{
    QString triTexte = ui->comboBox_2->currentText().trimmed();
    if      (triTexte == "ID employé")  currentOrderCol = "ID_EMPLOYE";
    else if (triTexte == "Nom")         currentOrderCol = "NOME";
    else if (triTexte == "Num_license") currentOrderCol = "LPAD(NUM_LICENSE, 20, '0')";
    else if (triTexte == "Contact")     currentOrderCol = "CONTACT";
    else                                currentOrderCol = "ID_EMPLOYE";

    currentOrderDir = ui->comboBox_4->currentText().contains("Croissant") ? "ASC" : "DESC";
    ui->lineEdit_6->clear();
    refreshTable();

    QString sens = (currentOrderDir == "ASC") ? "↑" : "↓";
    ui->pushButton_5->setText(QString("✔ %1 %2").arg(triTexte, sens));
    QTimer::singleShot(2000, this, [this]() { ui->pushButton_5->setText("trier"); });
}

// ═════════════════════════════════════════════════════════════════
//  RECHERCHE
// ═════════════════════════════════════════════════════════════════
void MainWindow::rechercherEmploye()
{
    QString texte = ui->lineEdit_6->text().trimmed();
    if (texte.isEmpty()) { refreshTable(); return; }

    QString t = texte;
    t.replace("'", "''");
    QString safeCol      = (currentOrderCol == "ROLE") ? "\"ROLE\"" : currentOrderCol;
    QString colRecherche = ui->comboBox_5->currentText().trimmed();
    QString whereClause;

    if      (colRecherche == "ID employé")  whereClause = QString("UPPER(CAST(ID_EMPLOYE AS VARCHAR2(20))) LIKE UPPER('%%%1%%')").arg(t);
    else if (colRecherche == "Nom")         whereClause = QString("UPPER(NOME) LIKE UPPER('%%%1%%')").arg(t);
    else if (colRecherche == "Num_license") whereClause = QString("UPPER(NUM_LICENSE) LIKE UPPER('%%%1%%')").arg(t);
    else if (colRecherche == "Contact")     whereClause = QString("UPPER(CONTACT) LIKE UPPER('%%%1%%')").arg(t);
    else if (colRecherche == "Role")        whereClause = QString("UPPER(ROLE) LIKE UPPER('%%%1%%')").arg(t);
    else whereClause = QString(
                          "UPPER(CAST(ID_EMPLOYE AS VARCHAR2(20))) LIKE UPPER('%%%1%%') "
                          "OR UPPER(NOME) LIKE UPPER('%%%1%%') "
                          "OR UPPER(NUM_LICENSE) LIKE UPPER('%%%1%%') "
                          "OR UPPER(CONTACT) LIKE UPPER('%%%1%%') "
                          "OR UPPER(ROLE) LIKE UPPER('%%%1%%')").arg(t);

    QString sql = QString(
                      "SELECT ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE "
                      "FROM EMPLOYE WHERE %1 ORDER BY %2 %3"
                      ).arg(whereClause, safeCol, currentOrderDir);

    model->setQuery(sql);
    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Num Licence");
    model->setHeaderData(3, Qt::Horizontal, "Contact");
    model->setHeaderData(4, Qt::Horizontal, "Rôle");
    model->setHeaderData(5, Qt::Horizontal, "Mot de passe");
    ui->tableView->hideColumn(5);
    ui->tableView->resizeColumnsToContents();
}

// ═════════════════════════════════════════════════════════════════
//  AJOUTER
// ═════════════════════════════════════════════════════════════════
void MainWindow::ajouterEmploye()
{
    if (!hasPermission(ROLE_RH)) {
        QMessageBox::warning(this, "Permission refusée",
                             "Vous n'avez pas les droits pour ajouter un employé.");
        return;
    }

    QString id    = ui->lineEdit->text().trimmed();
    QString nom   = ui->lineEdit_4->text().trimmed();
    QString lic   = ui->lineEdit_3->text().trimmed().toUpper();
    QString tel   = ui->lineEdit_2->text().trimmed();
    QString email = ui->lineEdit_7->text().trimmed();
    QString role  = ui->comboBox->currentText();
    QString mdp   = ui->lineEdit_5->text().trimmed();

    if (id.isEmpty() || nom.isEmpty() || lic.isEmpty() ||
        tel.isEmpty() || email.isEmpty() ||
        role == "Selectionner" || mdp.isEmpty()) {
        QMessageBox::warning(this, "Formulaire incomplet",
                             "Veuillez remplir tous les champs !");
        return;
    }

    // Validation du numéro de licence (UNIQUEMENT MAJUSCULES ET CHIFFRES)
    QRegularExpression licenceRegex("^[A-Z0-9]{4,20}$");
    if (!licenceRegex.match(lic).hasMatch()) {
        QMessageBox::warning(this, "Licence invalide",
                             "Le numéro de licence doit contenir :\n"
                             "- Uniquement des LETTRES MAJUSCULES et des CHIFFRES\n"
                             "- Entre 4 et 20 caractères\n"
                             "Exemple: MAR12345, LIC2024, EMP001");
        ui->lineEdit_3->setFocus();
        ui->lineEdit_3->setStyleSheet(
            "QLineEdit { border:2px solid #E53935; border-radius:10px;"
            "padding:10px; background:#FFEBEE; }");
        return;
    }
    ui->lineEdit_3->setStyleSheet("");

    // Validation téléphone tunisien
    QRegularExpression reTel("^(\\+216)?[2-9][0-9]{7}$");
    if (!reTel.match(tel).hasMatch()) {
        QMessageBox::warning(this, "Téléphone invalide",
                             "Format attendu : 8 chiffres commençant par 2-9\n"
                             "Exemple : 23256057 ou +21623256057");
        ui->lineEdit_2->setFocus();
        ui->lineEdit_2->setStyleSheet(
            "QLineEdit { border:2px solid #E53935; border-radius:10px;"
            "padding:10px; background:#FFEBEE; }");
        return;
    }
    ui->lineEdit_2->setStyleSheet("");

    // Validation email
    QRegularExpression reMail("^[\\w\\.\\-]+@[\\w\\-]+\\.[a-zA-Z]{2,}$");
    if (!reMail.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide",
                             "Format attendu : nom@domaine.com");
        ui->lineEdit_7->setFocus();
        ui->lineEdit_7->setStyleSheet(
            "QLineEdit { border:2px solid #E53935; border-radius:10px;"
            "padding:10px; background:#FFEBEE; }");
        return;
    }
    ui->lineEdit_7->setStyleSheet("");

    QSqlQuery chk;
    chk.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    chk.bindValue(":id", id.toInt());
    if (chk.exec() && chk.next() && chk.value(0).toInt() > 0) {
        QMessageBox::warning(this, "ID existant", "Un employé avec cet ID existe déjà.");
        return;
    }

    // Vérifier si le numéro de licence existe déjà
    QSqlQuery chkLic;
    chkLic.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE NUM_LICENSE=:lic");
    chkLic.bindValue(":lic", lic);
    if (chkLic.exec() && chkLic.next() && chkLic.value(0).toInt() > 0) {
        QMessageBox::warning(this, "Licence existante",
                             "Ce numéro de licence est déjà attribué à un autre employé.");
        ui->lineEdit_3->setFocus();
        return;
    }

    QString contact = tel + "|" + email;

    QSqlQuery q;
    q.prepare("INSERT INTO EMPLOYE(ID_EMPLOYE,NOME,NUM_LICENSE,CONTACT,ROLE,MOT_DE_PASSE) "
              "VALUES(:id,:nom,:lic,:contact,:role,:mdp)");
    q.bindValue(":id",      id.toInt());
    q.bindValue(":nom",     nom);
    q.bindValue(":lic",     lic);
    q.bindValue(":contact", contact);
    q.bindValue(":role",    role);
    q.bindValue(":mdp",     mdp);

    if (q.exec()) {
        QMessageBox::information(this, "Succès", "Employé ajouté avec succès !");
        refreshTable();
        clearForm();
    } else {
        QMessageBox::critical(this, "Erreur",
                              "Erreur lors de l'ajout :\n" + q.lastError().text());
    }
}

// ═════════════════════════════════════════════════════════════════
//  MODIFIER
// ═════════════════════════════════════════════════════════════════
void MainWindow::modifierEmploye()
{
    if (!hasPermission(ROLE_RH)) {
        QMessageBox::warning(this, "Permission refusée",
                             "Vous n'avez pas les droits pour modifier un employé.");
        return;
    }

    QString id    = ui->lineEdit->text().trimmed();
    QString nom   = ui->lineEdit_4->text().trimmed();
    QString lic   = ui->lineEdit_3->text().trimmed().toUpper();
    QString tel   = ui->lineEdit_2->text().trimmed();
    QString email = ui->lineEdit_7->text().trimmed();
    QString role  = ui->comboBox->currentText();
    QString mdp   = ui->lineEdit_5->text().trimmed();

    if (id.isEmpty() || id == "0") {
        QMessageBox::warning(this, "ID invalide", "Sélectionnez un employé.");
        return;
    }
    if (nom.isEmpty() || lic.isEmpty() || tel.isEmpty() ||
        email.isEmpty() || role == "Selectionner" || mdp.isEmpty()) {
        QMessageBox::warning(this, "Champ obligatoire", "Veuillez remplir tous les champs !");
        return;
    }

    // Validation du numéro de licence (UNIQUEMENT MAJUSCULES ET CHIFFRES)
    QRegularExpression licenceRegex("^[A-Z0-9]{4,20}$");
    if (!licenceRegex.match(lic).hasMatch()) {
        QMessageBox::warning(this, "Licence invalide",
                             "Le numéro de licence doit contenir :\n"
                             "- Uniquement des LETTRES MAJUSCULES et des CHIFFRES\n"
                             "- Entre 4 et 20 caractères\n"
                             "Exemple: MAR12345, LIC2024, EMP001");
        ui->lineEdit_3->setFocus();
        return;
    }

    QRegularExpression reTel("^(\\+216)?[2-9][0-9]{7}$");
    if (!reTel.match(tel).hasMatch()) {
        QMessageBox::warning(this, "Téléphone invalide",
                             "Format attendu : 8 chiffres (ex: 23256057)");
        ui->lineEdit_2->setFocus();
        return;
    }

    QRegularExpression reMail("^[\\w\\.\\-]+@[\\w\\-]+\\.[a-zA-Z]{2,}$");
    if (!reMail.match(email).hasMatch()) {
        QMessageBox::warning(this, "Email invalide", "Format attendu : nom@domaine.com");
        ui->lineEdit_7->setFocus();
        return;
    }

    QString contact = tel + "|" + email;

    QSqlQuery q;
    q.prepare("UPDATE EMPLOYE SET NOME=:nom, NUM_LICENSE=:lic, CONTACT=:contact,"
              "ROLE=:role, MOT_DE_PASSE=:mdp WHERE ID_EMPLOYE=:id");
    q.bindValue(":nom",     nom);
    q.bindValue(":lic",     lic);
    q.bindValue(":contact", contact);
    q.bindValue(":role",    role);
    q.bindValue(":mdp",     mdp);
    q.bindValue(":id",      id.toInt());

    if (q.exec() && q.numRowsAffected() > 0) {
        QMessageBox::information(this, "Succès", "Employé modifié avec succès !");
        refreshTable();
        clearForm();
    } else {
        QMessageBox::warning(this, "Non trouvé", "Aucun employé avec l'ID " + id);
    }
}

// ═════════════════════════════════════════════════════════════════
//  SUPPRIMER
// ═════════════════════════════════════════════════════════════════
void MainWindow::supprimerEmploye()
{
    if (!hasPermission(ROLE_ADMIN)) {
        QMessageBox::warning(this, "Permission refusée",
                             "Seul un administrateur peut supprimer un employé.");
        return;
    }

    QString id = ui->lineEdit->text().trimmed();
    QModelIndexList sel = ui->tableView->selectionModel()->selectedRows();

    if (sel.isEmpty() && id.isEmpty()) {
        QMessageBox::warning(this, "Aucune sélection",
                             "Sélectionnez un employé dans la liste.");
        return;
    }

    QSqlQuery q;
    if (!id.isEmpty()) {
        if (QMessageBox::question(this, "Confirmation",
                                  QString("Supprimer l'employé ID %1 ?").arg(id),
                                  QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) return;
        q.prepare("DELETE FROM EMPLOYE WHERE ID_EMPLOYE=:id");
        q.bindValue(":id", id.toInt());
    } else {
        int row = searchModel->mapToSource(sel.first()).row();
        QString nome = model->data(model->index(row, 1)).toString();
        if (QMessageBox::question(this, "Confirmation",
                                  QString("Supprimer l'employé « %1 » ?").arg(nome),
                                  QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) return;
        q.prepare("DELETE FROM EMPLOYE WHERE NOME=:nome");
        q.bindValue(":nome", nome);
    }

    if (q.exec() && q.numRowsAffected() > 0) {
        QMessageBox::information(this, "Succès", "Employé supprimé avec succès !");
        refreshTable();
        clearForm();
    } else {
        QMessageBox::warning(this, "Non trouvé", "Aucun employé trouvé pour la suppression.");
    }
}

// ═════════════════════════════════════════════════════════════════
//  FORMULAIRE
// ═════════════════════════════════════════════════════════════════
void MainWindow::clearForm()
{
    ui->lineEdit->clear();
    ui->lineEdit_4->clear();
    ui->lineEdit_3->clear();
    ui->lineEdit_2->clear();
    ui->lineEdit_7->clear();
    ui->lineEdit_5->clear();
    ui->comboBox->setCurrentIndex(0);
}

void MainWindow::onTableClicked(const QModelIndex &index)
{
    if (!index.isValid()) return;
    QModelIndex src = searchModel->mapToSource(index);
    int row = src.row();

    ui->lineEdit->setText(model->data(model->index(row, 0)).toString());
    ui->lineEdit_4->setText(model->data(model->index(row, 1)).toString());
    ui->lineEdit_3->setText(model->data(model->index(row, 2)).toString());

    QString contact = model->data(model->index(row, 3)).toString();
    QStringList parts = contact.split("|");
    ui->lineEdit_2->setText(parts.size() > 0 ? parts[0] : contact);
    ui->lineEdit_7->setText(parts.size() > 1 ? parts[1] : "");

    QString role = model->data(model->index(row, 4)).toString();
    int idx = ui->comboBox->findText(role);
    ui->comboBox->setCurrentIndex(idx >= 0 ? idx : 0);
    ui->lineEdit_5->setText(model->data(model->index(row, 5)).toString());
}

// ═════════════════════════════════════════════════════════════════
//  CONSULTER
// ═════════════════════════════════════════════════════════════════
void MainWindow::consulterEmploye()
{
    QString id = ui->lineEdit->text().trimmed();

    if (id.isEmpty()) {
        QModelIndexList sel = ui->tableView->selectionModel()->selectedRows();
        if (sel.isEmpty()) {
            QMessageBox::warning(this, "Aucune sélection",
                                 "Cliquez sur un employé dans la liste\n"
                                 "ou saisissez un ID dans le formulaire.");
            return;
        }
        id = model->data(model->index(
                             searchModel->mapToSource(sel.first()).row(), 0)).toString();
    }

    QSqlQuery q;
    q.prepare("SELECT ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE "
              "FROM EMPLOYE WHERE ID_EMPLOYE = :id");
    q.bindValue(":id", id.toInt());

    if (!q.exec() || !q.next()) {
        QMessageBox::warning(this, "Introuvable",
                             "Aucun employé trouvé avec l'ID : " + id);
        return;
    }

    QString empId      = q.value(0).toString();
    QString empNom     = q.value(1).toString();
    QString empLic     = q.value(2).toString();
    QString empContact = q.value(3).toString();
    QString empRole    = q.value(4).toString();

    QStringList parts = empContact.split("|");
    QString empTel   = parts.size() > 0 ? parts[0] : empContact;
    QString empEmail = parts.size() > 1 ? parts[1] : "";

    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle("Fiche Employé");
    dlg->setFixedSize(420, 560);
    dlg->setModal(true);
    dlg->setStyleSheet(R"(
        QDialog {
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                stop:0 #E8F4F8, stop:1 #D1E7ED);
        }
    )");

    QVBoxLayout *mainLay = new QVBoxLayout(dlg);
    mainLay->setContentsMargins(28, 24, 28, 24);
    mainLay->setSpacing(12);

    QLabel *avatar = new QLabel(dlg);
    avatar->setFixedSize(72, 72);
    avatar->setAlignment(Qt::AlignCenter);
    QString av = empNom.isEmpty() ? "?" : QString(empNom[0]).toUpper();
    avatar->setText(av);

    QString avatarBg =
        (empRole == "Administration") ?
            "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #E53935,stop:1 #B71C1C)" :
            (empRole == "Responsable RH") ?
                "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #FF8C00,stop:1 #E65100)" :
                "qlineargradient(x1:0,y1:0,x2:1,y2:1,stop:0 #1E88E5,stop:1 #0D47A1)";

    avatar->setStyleSheet(QString(R"(
        QLabel {
            font-size: 30px; font-weight: bold; color: white;
            background: %1;
            border-radius: 36px;
        }
    )").arg(avatarBg));

    QHBoxLayout *avatarRow = new QHBoxLayout();
    avatarRow->addStretch();
    avatarRow->addWidget(avatar);
    avatarRow->addStretch();
    mainLay->addLayout(avatarRow);

    QLabel *title = new QLabel("Fiche Employé", dlg);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "font-size:20px; font-weight:bold; color:#1565C0; background:transparent;");
    mainLay->addWidget(title);

    QLabel *subtitle = new QLabel("Informations complètes du compte", dlg);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "font-size:12px; color:#546E7A; background:transparent; font-weight:normal;");
    mainLay->addWidget(subtitle);

    QString badgeColor =
        (empRole == "Administration") ? "#E53935" :
            (empRole == "Responsable RH") ? "#FF8C00" : "#43A047";

    QLabel *roleBadge = new QLabel(empRole, dlg);
    roleBadge->setAlignment(Qt::AlignCenter);
    roleBadge->setFixedHeight(28);
    roleBadge->setStyleSheet(QString(
                                 "QLabel { background:%1; color:white; border-radius:14px;"
                                 "font-weight:bold; font-size:12px; padding:0 20px; }"
                                 ).arg(badgeColor));

    QHBoxLayout *badgeRow = new QHBoxLayout();
    badgeRow->addStretch();
    badgeRow->addWidget(roleBadge);
    badgeRow->addStretch();
    mainLay->addLayout(badgeRow);

    mainLay->addSpacing(4);

    auto makeInfoCard = [&](const QString& icon, const QString& labelText,
                            const QString& value) -> QWidget* {
        QWidget *card = new QWidget(dlg);
        card->setMinimumHeight(56);
        card->setStyleSheet(R"(
            QWidget {
                background: white;
                border-radius: 12px;
                border: 1px solid #E0F0F5;
            }
        )");

        QHBoxLayout *hlay = new QHBoxLayout(card);
        hlay->setContentsMargins(14, 8, 14, 8);
        hlay->setSpacing(12);

        QLabel *ico = new QLabel(icon, card);
        ico->setFixedSize(36, 36);
        ico->setAlignment(Qt::AlignCenter);
        ico->setStyleSheet(
            "font-size:18px; background:#E3F2FD;"
            "border-radius:18px; border:none;");

        QVBoxLayout *textLay = new QVBoxLayout();
        textLay->setSpacing(1);
        textLay->setContentsMargins(0,0,0,0);

        QLabel *lbl = new QLabel(labelText.toUpper(), card);
        lbl->setStyleSheet(
            "font-size:10px; color:#90A4AE; font-weight:bold;"
            "background:transparent; border:none;");

        QLabel *val = new QLabel(value, card);
        val->setStyleSheet(
            "font-size:14px; color:#1A237E; font-weight:bold;"
            "background:transparent; border:none;");

        textLay->addWidget(lbl);
        textLay->addWidget(val);
        hlay->addWidget(ico);
        hlay->addLayout(textLay);
        hlay->addStretch();
        return card;
    };

    mainLay->addWidget(makeInfoCard("🪪", "ID Employé",       empId));
    mainLay->addWidget(makeInfoCard("👤", "Nom",              empNom));
    mainLay->addWidget(makeInfoCard("📋", "Numéro de Licence", empLic));
    mainLay->addWidget(makeInfoCard("📞", "Téléphone",        empTel));
    mainLay->addWidget(makeInfoCard("✉",  "Email",            empEmail));

    mainLay->addSpacing(6);

    QPushButton *closeBtn = new QPushButton("✕   Fermer", dlg);
    closeBtn->setMinimumHeight(44);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #1E88E5, stop:1 #42A5F5);
            color: white; border: none; border-radius: 12px;
            font-size: 14px; font-weight: bold;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #1565C0, stop:1 #1E88E5);
        }
        QPushButton:pressed { background: #0D47A1; }
    )");
    mainLay->addWidget(closeBtn);

    connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
    dlg->exec();
    delete dlg;
}

// ═════════════════════════════════════════════════════════════════
//  STATISTIQUES
// ═════════════════════════════════════════════════════════════════
void MainWindow::afficherStatistiques()
{
    QSqlQuery q;
    int total = 0;
    q.exec("SELECT COUNT(*) FROM EMPLOYE");
    if (q.next()) total = q.value(0).toInt();

    if (total == 0) {
        QMessageBox::information(this, "Statistiques", "Aucun employé enregistré.");
        return;
    }

    QMap<QString, int> parRole;
    q.exec("SELECT ROLE, COUNT(*) FROM EMPLOYE GROUP BY ROLE ORDER BY COUNT(*) DESC");
    while (q.next())
        parRole[q.value(0).toString()] = q.value(1).toInt();

    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle("📊 Statistiques des Employés");
    dlg->setMinimumSize(860, 600);
    dlg->setModal(true);
    dlg->setStyleSheet(R"(
        QDialog {
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                stop:0 #E8F4F8, stop:1 #D1E7ED);
        }
        QLabel { background: transparent; }
        QPushButton {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #1E88E5, stop:1 #42A5F5);
            color: white; border: none; border-radius: 12px;
            padding: 10px 30px; font-size: 13px; font-weight: bold;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #1565C0, stop:1 #1E88E5);
        }
    )");

    QVBoxLayout *mainLay = new QVBoxLayout(dlg);
    mainLay->setContentsMargins(28, 24, 28, 24);
    mainLay->setSpacing(18);

    QLabel *titleLbl = new QLabel("📊   Tableau de bord des Employés", dlg);
    titleLbl->setStyleSheet(
        "font-size:20px; font-weight:bold; color:#1565C0;"
        "padding-bottom:10px; border-bottom:2px solid #B0D8E8;");
    mainLay->addWidget(titleLbl);

    QHBoxLayout *kpiRow = new QHBoxLayout();
    kpiRow->setSpacing(14);

    auto makeKpi = [&](const QString& icon, const QString& val,
                       const QString& label, const QString& color) -> QWidget* {
        QWidget *card = new QWidget(dlg);
        card->setMinimumHeight(90);
        card->setStyleSheet(QString(
                                "QWidget { background:white; border:2px solid %1; border-radius:14px; }"
                                ).arg(color));
        QVBoxLayout *cl = new QVBoxLayout(card);
        cl->setContentsMargins(16, 12, 16, 12);
        cl->setSpacing(4);
        QLabel *topRow = new QLabel(icon + "  " + val, card);
        topRow->setStyleSheet(QString(
                                  "font-size:22px; font-weight:900; color:%1; border:none;").arg(color));
        QLabel *lbl = new QLabel(label, card);
        lbl->setStyleSheet("font-size:11px; color:#78909C; border:none; font-weight:normal;");
        cl->addWidget(topRow);
        cl->addWidget(lbl);
        return card;
    };

    QString topRole  = parRole.isEmpty() ? "-" : parRole.firstKey();
    int     topCount = parRole.isEmpty() ? 0   : parRole.first();
    int     pct      = total > 0 ? (topCount * 100 / total) : 0;

    kpiRow->addWidget(makeKpi("👥", QString::number(total),          "Total employés",        "#1E88E5"));
    kpiRow->addWidget(makeKpi("🏆", topRole,                          "Rôle dominant",         "#FF8C00"));
    kpiRow->addWidget(makeKpi("📌", QString::number(parRole.size()), "Rôles distincts",       "#43A047"));
    kpiRow->addWidget(makeKpi("📈", QString("%1%").arg(pct),          "Part du rôle dominant", "#E53935"));
    mainLay->addLayout(kpiRow);

    QHBoxLayout *chartsRow = new QHBoxLayout();
    chartsRow->setSpacing(16);

    QWidget *barWidget = new QWidget(dlg);
    barWidget->setMinimumSize(400, 280);
    barWidget->setStyleSheet(
        "background:white; border:2px solid #B0D8E8; border-radius:14px;");

    QPixmap barPix(400, 280);
    barPix.fill(Qt::white);
    {
        QPainter p(&barPix);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawRoundedRect(0, 0, 400, 280, 14, 14);

        p.setPen(QColor("#1565C0"));
        p.setFont(QFont("Segoe UI", 11, QFont::Bold));
        p.drawText(QRect(0, 12, 400, 22), Qt::AlignCenter, "Répartition par Rôle");

        if (!parRole.isEmpty()) {
            QStringList roles = parRole.keys();
            QList<int>   vals  = parRole.values();
            int n      = roles.size();
            int maxVal = *std::max_element(vals.begin(), vals.end());
            int cL=55, cR=380, cT=48, cB=220;
            int cW=cR-cL, cH=cB-cT;

            for (int g=0; g<=4; ++g) {
                int y = cB - g*cH/4;
                p.setPen(QPen(QColor("#E0F0F5"), 1));
                p.drawLine(cL, y, cR, y);
                p.setFont(QFont("Segoe UI", 8));
                p.setPen(QColor("#90A4AE"));
                p.drawText(QRect(0, y-8, cL-4, 16),
                           Qt::AlignRight|Qt::AlignVCenter,
                           QString::number(g*maxVal/4));
            }

            QList<QColor> pal = {
                QColor("#1E88E5"), QColor("#FF8C00"),
                QColor("#43A047"), QColor("#E53935"),
                QColor("#8E24AA"), QColor("#00ACC1")
            };
            int barW = qMax(28, (cW/n)-16);
            int gap  = (cW - barW*n)/(n+1);

            for (int i=0; i<n; ++i) {
                int bH  = maxVal>0 ? (vals[i]*cH/maxVal) : 0;
                int bx  = cL + gap + i*(barW+gap);
                int by  = cB - bH;
                QColor col = pal[i%pal.size()];
                QLinearGradient grad(bx, by, bx, cB);
                grad.setColorAt(0, col);
                grad.setColorAt(1, col.lighter(160));
                p.setBrush(grad);
                p.setPen(Qt::NoPen);
                p.drawRoundedRect(bx, by, barW, bH, 6, 6);
                p.setPen(col);
                p.setFont(QFont("Segoe UI", 9, QFont::Bold));
                p.drawText(QRect(bx, by-18, barW, 16),
                           Qt::AlignCenter, QString::number(vals[i]));
                p.setPen(QColor("#546E7A"));
                p.setFont(QFont("Segoe UI", 8));
                QString s = roles[i];
                if (s.length()>10) s=s.left(9)+"…";
                p.drawText(QRect(bx-6, cB+4, barW+12, 28),
                           Qt::AlignCenter|Qt::TextWordWrap, s);
            }
            p.setPen(QPen(QColor("#B0D8E8"), 2));
            p.drawLine(cL, cT, cL, cB);
            p.drawLine(cL, cB, cR, cB);
        }
    }
    QLabel *barLbl = new QLabel(barWidget);
    barLbl->setPixmap(barPix);
    barLbl->setGeometry(0, 0, 400, 280);

    QWidget *pieWidget = new QWidget(dlg);
    pieWidget->setMinimumSize(320, 280);
    pieWidget->setStyleSheet(
        "background:white; border:2px solid #B0D8E8; border-radius:14px;");

    QPixmap piePix(320, 280);
    piePix.fill(Qt::white);
    {
        QPainter p(&piePix);
        p.setRenderHint(QPainter::Antialiasing);
        p.setPen(Qt::NoPen);
        p.setBrush(Qt::white);
        p.drawRoundedRect(0, 0, 320, 280, 14, 14);

        p.setPen(QColor("#1565C0"));
        p.setFont(QFont("Segoe UI", 11, QFont::Bold));
        p.drawText(QRect(0, 12, 320, 22), Qt::AlignCenter, "Parts par Rôle (%)");

        if (!parRole.isEmpty() && total>0) {
            QStringList roles = parRole.keys();
            QList<int>   vals  = parRole.values();
            QList<QColor> pal = {
                QColor("#1E88E5"), QColor("#FF8C00"),
                QColor("#43A047"), QColor("#E53935"),
                QColor("#8E24AA"), QColor("#00ACC1")
            };
            QRect pieRect(18, 44, 150, 150);
            double startAngle = 90.0*16;
            for (int i=0; i<vals.size(); ++i) {
                double span = (double)vals[i]/total*360.0*16;
                QColor col  = pal[i%pal.size()];
                p.setBrush(col);
                p.setPen(QPen(Qt::white, 2));
                p.drawPie(pieRect, (int)startAngle, (int)span);
                startAngle -= span;
            }
            p.setBrush(Qt::white);
            p.setPen(Qt::NoPen);
            p.drawEllipse(pieRect.adjusted(40, 40, -40, -40));
            p.setPen(QColor("#1565C0"));
            p.setFont(QFont("Segoe UI", 14, QFont::Bold));
            p.drawText(pieRect.adjusted(40, 40, -40, -40),
                       Qt::AlignCenter, QString::number(total));
            p.setFont(QFont("Segoe UI", 8));
            p.setPen(QColor("#90A4AE"));
            p.drawText(QRect(pieRect.x()+40, pieRect.y()+40+22,
                             pieRect.width()-80, 18),
                       Qt::AlignCenter, "total");

            int ly=50;
            for (int i=0; i<qMin(roles.size(), 6); ++i) {
                QColor col = pal[i%pal.size()];
                p.setBrush(col);
                p.setPen(Qt::NoPen);
                p.drawRoundedRect(178, ly, 12, 12, 3, 3);
                p.setPen(QColor("#37474F"));
                p.setFont(QFont("Segoe UI", 9, QFont::Bold));
                QString sr = roles[i];
                if (sr.length()>13) sr=sr.left(12)+"…";
                p.drawText(QRect(196, ly, 116, 14),
                           Qt::AlignLeft|Qt::AlignVCenter, sr);
                int pctI = vals[i]*100/total;
                p.setPen(QColor("#78909C"));
                p.setFont(QFont("Segoe UI", 8));
                p.drawText(QRect(196, ly+14, 116, 12),
                           Qt::AlignLeft,
                           QString("%1 emp. · %2%").arg(vals[i]).arg(pctI));
                ly+=36;
            }
        }
    }
    QLabel *pieLbl = new QLabel(pieWidget);
    pieLbl->setPixmap(piePix);
    pieLbl->setGeometry(0, 0, 320, 280);

    chartsRow->addWidget(barWidget, 55);
    chartsRow->addWidget(pieWidget, 45);
    mainLay->addLayout(chartsRow);

    QHBoxLayout *btnRow = new QHBoxLayout();
    btnRow->addStretch();
    QPushButton *closeBtn = new QPushButton("✕   Fermer", dlg);
    closeBtn->setMinimumWidth(150);
    closeBtn->setMinimumHeight(42);
    btnRow->addWidget(closeBtn);
    btnRow->addStretch();
    mainLay->addLayout(btnRow);

    connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::accept);
    dlg->exec();
    delete dlg;
}

// ═════════════════════════════════════════════════════════════════
//  PAGE LOGIN
// ═════════════════════════════════════════════════════════════════
void MainWindow::setupLoginPage()
{
    tentatives = 0;
    QWidget *authTab = ui->tabWidget->widget(1);

    if (authTab->layout()) {
        QLayout *old = authTab->layout();
        QLayoutItem *item;
        while ((item = old->takeAt(0)) != nullptr) {
            delete item->widget();
            delete item;
        }
        delete old;
    }

    // Fond bleu dégradé
    authTab->setStyleSheet(
        "QWidget { background: qlineargradient(x1:0,y1:0,x2:1,y2:1,"
        "stop:0 #B2EBF2, stop:0.5 #81D4FA, stop:1 #4DD0E1); }"
        );

    QVBoxLayout *mainLayout = new QVBoxLayout(authTab);
    mainLayout->setAlignment(Qt::AlignCenter);
    mainLayout->setContentsMargins(0, 0, 0, 0);

    // ── Carte centrale ────────────────────────────────────────────
    QWidget *card = new QWidget(authTab);
    card->setFixedSize(420, 500);
    card->setStyleSheet(R"(
        QWidget {
            background: rgba(255,255,255,0.88);
            border-radius: 24px;
        }
        QLabel {
            background: transparent;
            color: #0D47A1;
            font-weight: 600;
            font-size: 13px;
        }
        QLineEdit {
            background: white;
            border: 2px solid #81D4FA;
            border-radius: 10px;
            padding: 10px;
            color: #1A237E;
            font-size: 13px;
            min-height: 36px;
        }
        QLineEdit:focus {
            border: 2px solid #0288D1;
            background: #F0F9FF;
        }
        QPushButton {
            border-radius: 12px;
            font-size: 13px;
            font-weight: bold;
            min-height: 42px;
        }
    )");

    QVBoxLayout *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(36, 20, 36, 20);
    cardLayout->setSpacing(8);

    // Météo
    weatherLabel = new QLabel("⚓ Chargement météo...", card);
    weatherLabel->setAlignment(Qt::AlignCenter);
    weatherLabel->setFixedHeight(34);
    weatherLabel->setStyleSheet(
        "background:#E3F2FD; border-radius:10px; padding:6px;"
        "color:#0277BD; font-size:12px; font-weight:bold;");
    cardLayout->addWidget(weatherLabel);

    cardLayout->addSpacing(4);

    // Icône ancre
    QLabel *icon = new QLabel("⚓", card);
    icon->setAlignment(Qt::AlignCenter);
    icon->setStyleSheet("font-size:38px; background:transparent;");
    cardLayout->addWidget(icon);

    // Titre
    QLabel *title = new QLabel("Port Management", card);
    title->setAlignment(Qt::AlignCenter);
    title->setStyleSheet(
        "font-size:22px; font-weight:bold; color:#0D47A1; background:transparent;");
    cardLayout->addWidget(title);

    // Sous-titre
    QLabel *subtitle = new QLabel("Connectez-vous pour accéder au système", card);
    subtitle->setAlignment(Qt::AlignCenter);
    subtitle->setStyleSheet(
        "color:#546E7A; font-size:12px; font-weight:normal; background:transparent;");
    cardLayout->addWidget(subtitle);

    // Séparateur
    QFrame *line = new QFrame(card);
    line->setFrameShape(QFrame::HLine);
    line->setStyleSheet("background:#B3E5FC; max-height:1px; border:none;");
    cardLayout->addWidget(line);

    cardLayout->addSpacing(4);

    // ID Employé
    QLabel *loginLabel = new QLabel("ID Employé", card);
    cardLayout->addWidget(loginLabel);

    loginEdit = new QLineEdit(card);
    loginEdit->setPlaceholderText("Entrez votre ID employé...");
    loginEdit->setValidator(new QIntValidator(1, 999999, card));
    cardLayout->addWidget(loginEdit);

    // Mot de passe
    QLabel *mdpLabel = new QLabel("Mot de passe", card);
    cardLayout->addWidget(mdpLabel);

    loginMdpEdit = new QLineEdit(card);
    loginMdpEdit->setPlaceholderText("Entrez votre mot de passe...");
    loginMdpEdit->setEchoMode(QLineEdit::Password);
    cardLayout->addWidget(loginMdpEdit);

    // Jauge force
    strengthBar = new QProgressBar(card);
    strengthBar->setRange(0, 100);
    strengthBar->setValue(0);
    strengthBar->setTextVisible(false);
    strengthBar->setFixedHeight(4);
    strengthBar->setStyleSheet(
        "QProgressBar { background:#E3F2FD; border-radius:2px; border:none; }"
        "QProgressBar::chunk { background:#90CAF9; border-radius:2px; }");
    cardLayout->addWidget(strengthBar);

    strengthLabel = new QLabel("", card);
    strengthLabel->setAlignment(Qt::AlignRight);
    strengthLabel->setStyleSheet(
        "font-size:11px; font-weight:normal; background:transparent; color:#78909C;");
    strengthLabel->setFixedHeight(16);
    cardLayout->addWidget(strengthLabel);

    // Erreur
    loginErrorLabel = new QLabel("", card);
    loginErrorLabel->setAlignment(Qt::AlignCenter);
    loginErrorLabel->setStyleSheet(
        "color:#E53935; font-size:11px; font-weight:normal; background:transparent;");
    loginErrorLabel->setFixedHeight(16);
    cardLayout->addWidget(loginErrorLabel);

    cardLayout->addSpacing(6);

    // Bouton Se connecter
    loginBtn = new QPushButton("Se connecter", card);
    loginBtn->setStyleSheet(R"(
        QPushButton {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #0288D1, stop:1 #29B6F6);
            color: white;
            border: none;
            border-radius: 12px;
            font-size: 14px;
            font-weight: bold;
            min-height: 44px;
        }
        QPushButton:hover {
            background: qlineargradient(x1:0,y1:0,x2:1,y2:0,
                stop:0 #0277BD, stop:1 #0288D1);
        }
        QPushButton:pressed { background: #01579B; }
    )");
    cardLayout->addWidget(loginBtn);

    // Lien mot de passe oublié
    QPushButton *forgotLink = new QPushButton("Mot de passe oublié ?", card);
    forgotLink->setFlat(true);
    forgotLink->setStyleSheet(R"(
        QPushButton {
            color: #0288D1;
            font-size: 12px;
            font-weight: bold;
            background: transparent;
            border: none;
            text-decoration: underline;
            min-height: 28px;
        }
        QPushButton:hover { color: #01579B; }
    )");
    cardLayout->addWidget(forgotLink);

    mainLayout->addWidget(card, 0, Qt::AlignCenter);

    connect(loginBtn,     &QPushButton::clicked,   this, &MainWindow::tenterConnexion);
    connect(loginMdpEdit, &QLineEdit::textChanged, this, &MainWindow::onLoginPasswordChanged);
    connect(forgotLink,   &QPushButton::clicked,   this, &MainWindow::ouvrirForgotMdp);

    fetchWeather();
}

// ═════════════════════════════════════════════════════════════════
//  CONNEXION
// ═════════════════════════════════════════════════════════════════
void MainWindow::tenterConnexion()
{
    QString login = loginEdit->text().trimmed();
    QString mdp   = loginMdpEdit->text().trimmed();

    if (login.isEmpty() || mdp.isEmpty()) {
        loginErrorLabel->setText("Veuillez remplir tous les champs !");
        return;
    }

    QSqlQuery q;
    q.prepare("SELECT ID_EMPLOYE, NOME, ROLE FROM EMPLOYE "
              "WHERE ID_EMPLOYE=:login AND MOT_DE_PASSE=:mdp");
    q.bindValue(":login", login.toInt());
    q.bindValue(":mdp",   mdp);

    if (q.exec() && q.next()) {
        currentUserId   = q.value(0).toInt();
        currentUserName = q.value(1).toString();
        currentUserRole = q.value(2).toString();

        updateUserInfoDisplay();
        updatePermissions();

        ui->tabWidget->setTabEnabled(0, true);
        ui->tabWidget->setCurrentIndex(0);

        loginErrorLabel->setText("");
        loginEdit->clear();
        loginMdpEdit->clear();
        tentatives = 0;
    } else {
        tentatives++;
        loginErrorLabel->setText(
            QString("Identifiant ou mot de passe incorrect. (%1 tentative(s))").arg(tentatives));
        loginMdpEdit->clear();
        loginMdpEdit->setFocus();
    }
}

// ═════════════════════════════════════════════════════════════════
//  FORCE MOT DE PASSE
// ═════════════════════════════════════════════════════════════════
void MainWindow::onLoginPasswordChanged(const QString &pwd)
{
    if (pwd.isEmpty()) {
        strengthBar->setValue(0);
        strengthLabel->setText("");
        return;
    }
    int score = 0;
    if (pwd.length() >= 8)                                    score += 25;
    if (pwd.contains(QRegularExpression("[A-Z]")))            score += 25;
    if (pwd.contains(QRegularExpression("[0-9]")))            score += 25;
    if (pwd.contains(QRegularExpression("[^A-Za-z0-9]")))     score += 25;

    QString color, label;
    if      (score <= 25) { color="#F44336"; label="Faible"; }
    else if (score <= 50) { color="#FF9800"; label="Moyen";  }
    else if (score <= 75) { color="#FDD835"; label="Bon";    }
    else                  { color="#43A047"; label="Fort";   }

    strengthBar->setValue(score);
    strengthBar->setStyleSheet(
        QString("QProgressBar::chunk { background: %1; }").arg(color));
    strengthLabel->setText(label);
    strengthLabel->setStyleSheet(QString("color: %1;").arg(color));
}

void MainWindow::toggleLoginPassword(bool checked)
{
    loginMdpEdit->setEchoMode(checked ? QLineEdit::Normal : QLineEdit::Password);
    loginEyeBtn->setText(checked ? "◎" : "◉");
}

// ═════════════════════════════════════════════════════════════════
//  MOT DE PASSE OUBLIÉ
// ═════════════════════════════════════════════════════════════════
void MainWindow::ouvrirForgotMdp() { showForgotPasswordDialog(); }

void MainWindow::showForgotPasswordDialog()
{
    QDialog *dlg = new QDialog(this);
    dlg->setWindowTitle("Mot de passe oublié");
    dlg->setFixedSize(420, 480);
    dlg->setModal(true);
    dlg->setStyleSheet(R"(
        QDialog {
            background: qlineargradient(x1:0,y1:0,x2:0,y2:1,
                stop:0 #E8F4F8, stop:1 #D1E7ED);
        }
        QLabel { background: transparent; color: #1A237E; }
        QLineEdit {
            background: white; border: 2px solid #81D4FA;
            border-radius: 10px; padding: 10px; color: #1A237E; font-size: 13px;
        }
        QLineEdit:focus { border: 3px solid #FFB74D; background: #FFF9E6; }
    )");

    QVBoxLayout *mainLay = new QVBoxLayout(dlg);
    mainLay->setContentsMargins(32, 24, 32, 24);
    mainLay->setSpacing(12);

    // ── Icône + Titre ─────────────────────────────────────────────
    QLabel *iconLbl = new QLabel("🔑", dlg);
    iconLbl->setAlignment(Qt::AlignCenter);
    iconLbl->setStyleSheet("font-size:38px; background:transparent;");
    mainLay->addWidget(iconLbl);

    QLabel *titleLbl = new QLabel("Récupération de mot de passe", dlg);
    titleLbl->setAlignment(Qt::AlignCenter);
    titleLbl->setStyleSheet(
        "font-size:17px; font-weight:bold; color:#1565C0; background:transparent;");
    mainLay->addWidget(titleLbl);

    // ── Indicateur d'étapes ───────────────────────────────────────
    QLabel *stepLbl = new QLabel("Étape 1 / 3  —  Vérification de l'identité", dlg);
    stepLbl->setObjectName("stepLbl");
    stepLbl->setAlignment(Qt::AlignCenter);
    stepLbl->setStyleSheet(
        "font-size:11px; color:#0288D1; font-weight:bold; background:transparent;");
    mainLay->addWidget(stepLbl);

    // Barre de progression étapes
    QProgressBar *stepBar = new QProgressBar(dlg);
    stepBar->setRange(0, 3);
    stepBar->setValue(1);
    stepBar->setTextVisible(false);
    stepBar->setFixedHeight(6);
    stepBar->setStyleSheet(R"(
        QProgressBar { background:#E0F0F5; border-radius:3px; border:none; }
        QProgressBar::chunk { background:#0288D1; border-radius:3px; }
    )");
    mainLay->addWidget(stepBar);

    QFrame *sep = new QFrame(dlg);
    sep->setFrameShape(QFrame::HLine);
    sep->setStyleSheet("background:#B0D8E8; max-height:1px;");
    mainLay->addWidget(sep);

    // ── Stack de pages (une par étape) ────────────────────────────
    QStackedWidget *stack = new QStackedWidget(dlg);
    stack->setStyleSheet("background:transparent;");
    mainLay->addWidget(stack);

    // ════ PAGE 1 : ID ═════════════════════════════════════════════
    QWidget *page1 = new QWidget();
    page1->setStyleSheet("background:transparent;");
    QVBoxLayout *lay1 = new QVBoxLayout(page1);
    lay1->setSpacing(10);

    QLabel *lbl1 = new QLabel("Entrez votre ID employé :", page1);
    lbl1->setStyleSheet("font-weight:bold; font-size:13px;");

    QLineEdit *idEdit = new QLineEdit(page1);
    idEdit->setPlaceholderText("Votre ID employé");
    idEdit->setValidator(new QIntValidator(1, 999999, this));
    idEdit->setMinimumHeight(42);

    QLabel *err1 = new QLabel("", page1);
    err1->setStyleSheet("color:#E53935; font-size:11px; background:transparent;");
    err1->setAlignment(Qt::AlignCenter);

    QPushButton *btn1 = new QPushButton("Suivant  →", page1);
    btn1->setMinimumHeight(42);
    btn1->setCursor(Qt::PointingHandCursor);
    btn1->setStyleSheet(R"(
        QPushButton {
            background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1E88E5,stop:1 #42A5F5);
            color:white; border:none; border-radius:12px;
            font-size:13px; font-weight:bold;
        }
        QPushButton:hover { background:qlineargradient(x1:0,y1:0,x2:1,y2:0,stop:0 #1565C0,stop:1 #1E88E5); }
        QPushButton:pressed { background:#0D47A1; }
    )");

    lay1->addWidget(lbl1);
    lay1->addWidget(idEdit);
    lay1->addWidget(err1);
    lay1->addStretch();
    lay1->addWidget(btn1);

    // ════ PAGE 2 : CONTACT ════════════════════════════════════════
    QWidget *page2 = new QWidget();
    page2->setStyleSheet("background:transparent;");
    QVBoxLayout *lay2 = new QVBoxLayout(page2);
    lay2->setSpacing(10);

    QLabel *nomTrouve = new QLabel("", page2);
    nomTrouve->setAlignment(Qt::AlignCenter);
    nomTrouve->setStyleSheet(
        "font-size:13px; font-weight:bold; color:#1565C0; background:transparent;");

    QLabel *lbl2 = new QLabel("Entrez votre numéro de téléphone :", page2);
    lbl2->setStyleSheet("font-weight:bold; font-size:13px;");

    QLineEdit *contactEdit = new QLineEdit(page2);
    contactEdit->setPlaceholderText("Votre numéro de téléphone...");
    contactEdit->setMinimumHeight(42);

    QLabel *err2 = new QLabel("", page2);
    err2->setStyleSheet("color:#E53935; font-size:11px; background:transparent;");
    err2->setAlignment(Qt::AlignCenter);

    QPushButton *btn2 = new QPushButton("Vérifier  →", page2);
    btn2->setMinimumHeight(42);
    btn2->setCursor(Qt::PointingHandCursor);
    btn2->setStyleSheet(btn1->styleSheet());

    lay2->addWidget(nomTrouve);
    lay2->addWidget(lbl2);
    lay2->addWidget(contactEdit);
    lay2->addWidget(err2);
    lay2->addStretch();
    lay2->addWidget(btn2);

    // ════ PAGE 3 : NOUVEAU MOT DE PASSE ══════════════════════════
    QWidget *page3 = new QWidget();
    page3->setStyleSheet("background:transparent;");
    QVBoxLayout *lay3 = new QVBoxLayout(page3);
    lay3->setSpacing(10);

    QLabel *lbl3a = new QLabel("Nouveau mot de passe :", page3);
    lbl3a->setStyleSheet("font-weight:bold; font-size:13px;");

    QLineEdit *newMdpEdit = new QLineEdit(page3);
    newMdpEdit->setPlaceholderText("Nouveau mot de passe...");
    newMdpEdit->setEchoMode(QLineEdit::Password);
    newMdpEdit->setMinimumHeight(42);

    QLabel *lbl3b = new QLabel("Confirmer le mot de passe :", page3);
    lbl3b->setStyleSheet("font-weight:bold; font-size:13px;");

    QLineEdit *confirmEdit = new QLineEdit(page3);
    confirmEdit->setPlaceholderText("Confirmez le mot de passe...");
    confirmEdit->setEchoMode(QLineEdit::Password);
    confirmEdit->setMinimumHeight(42);

    QLabel *err3 = new QLabel("", page3);
    err3->setStyleSheet("color:#E53935; font-size:11px; background:transparent;");
    err3->setAlignment(Qt::AlignCenter);

    QPushButton *btn3 = new QPushButton("✅  Réinitialiser", page3);
    btn3->setMinimumHeight(42);
    btn3->setCursor(Qt::PointingHandCursor);
    btn3->setStyleSheet(btn1->styleSheet());

    lay3->addWidget(lbl3a);
    lay3->addWidget(newMdpEdit);
    lay3->addWidget(lbl3b);
    lay3->addWidget(confirmEdit);
    lay3->addWidget(err3);
    lay3->addStretch();
    lay3->addWidget(btn3);

    // ════ PAGE 4 : SUCCÈS ═════════════════════════════════════════
    QWidget *page4 = new QWidget();
    page4->setStyleSheet("background:transparent;");
    QVBoxLayout *lay4 = new QVBoxLayout(page4);
    lay4->setAlignment(Qt::AlignCenter);
    lay4->setSpacing(14);

    QLabel *successIcon = new QLabel("✅", page4);
    successIcon->setAlignment(Qt::AlignCenter);
    successIcon->setStyleSheet("font-size:46px; background:transparent;");

    QLabel *successMsg = new QLabel("Mot de passe modifié avec succès !", page4);
    successMsg->setAlignment(Qt::AlignCenter);
    successMsg->setStyleSheet(
        "font-size:15px; font-weight:bold; color:#43A047; background:transparent;");

    QLabel *successSub = new QLabel(
        "Vous pouvez maintenant vous connecter\navec votre nouveau mot de passe.", page4);
    successSub->setAlignment(Qt::AlignCenter);
    successSub->setWordWrap(true);
    successSub->setStyleSheet(
        "font-size:12px; color:#546E7A; background:transparent; font-weight:normal;");

    lay4->addWidget(successIcon);
    lay4->addWidget(successMsg);
    lay4->addWidget(successSub);

    stack->addWidget(page1);  // index 0
    stack->addWidget(page2);  // index 1
    stack->addWidget(page3);  // index 2
    stack->addWidget(page4);  // index 3
    stack->setCurrentIndex(0);

    // ── Bouton Fermer (toujours visible) ──────────────────────────
    QPushButton *closeBtn = new QPushButton("✕  Fermer", dlg);
    closeBtn->setMinimumHeight(38);
    closeBtn->setCursor(Qt::PointingHandCursor);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background:#FFEBEE; color:#E53935;
            border:1px solid #FFCDD2; border-radius:10px;
            font-size:12px; font-weight:bold;
        }
        QPushButton:hover { background:#FFCDD2; border-color:#E53935; }
        QPushButton:pressed { background:#EF9A9A; }
    )");
    mainLay->addWidget(closeBtn);

    // Variable partagée entre les lambdas
    QString *nomEmploye = new QString();

    // ── Étape 1 : vérifier l'ID ───────────────────────────────────
    connect(btn1, &QPushButton::clicked, [=]() {
        QString id = idEdit->text().trimmed();
        if (id.isEmpty()) {
            err1->setText("❌ Veuillez entrer votre ID.");
            return;
        }
        QSqlQuery q;
        q.prepare("SELECT NOME FROM EMPLOYE WHERE ID_EMPLOYE=:id");
        q.bindValue(":id", id.toInt());
        if (q.exec() && q.next()) {
            *nomEmploye = q.value(0).toString();
            nomTrouve->setText(QString("👤  Bonjour, %1").arg(*nomEmploye));
            err1->setText("");
            stack->setCurrentIndex(1);
            stepLbl->setText("Étape 2 / 3  —  Vérification du contact");
            stepBar->setValue(2);
        } else {
            err1->setText("❌ Aucun employé trouvé avec cet ID.");
            idEdit->setStyleSheet(
                "QLineEdit { border:2px solid #E53935; border-radius:10px;"
                "padding:10px; background:#FFEBEE; }");
        }
    });
    connect(idEdit, &QLineEdit::textChanged, [=]() {
        err1->setText("");
        idEdit->setStyleSheet("");
    });

    // ── Étape 2 : vérifier le contact ────────────────────────────
    connect(btn2, &QPushButton::clicked, [=]() {
        QString contact = contactEdit->text().trimmed();
        if (contact.isEmpty()) {
            err2->setText("❌ Veuillez entrer votre numéro de téléphone.");
            return;
        }
        QString id = idEdit->text().trimmed();
        QSqlQuery q;
        q.prepare("SELECT CONTACT FROM EMPLOYE WHERE ID_EMPLOYE=:id");
        q.bindValue(":id", id.toInt());
        if (q.exec() && q.next()) {
            QString storedContact = q.value(0).toString();
            // CONTACT stocké comme "tel|email" — on extrait le téléphone
            QString storedTel = storedContact.split("|").first();
            if (storedTel == contact) {
                err2->setText("");
                stack->setCurrentIndex(2);
                stepLbl->setText("Étape 3 / 3  —  Nouveau mot de passe");
                stepBar->setValue(3);
            } else {
                err2->setText("❌ Numéro de téléphone incorrect.");
                contactEdit->setStyleSheet(
                    "QLineEdit { border:2px solid #E53935; border-radius:10px;"
                    "padding:10px; background:#FFEBEE; }");
            }
        }
    });
    connect(contactEdit, &QLineEdit::textChanged, [=]() {
        err2->setText("");
        contactEdit->setStyleSheet("");
    });

    // ── Étape 3 : nouveau mot de passe ────────────────────────────
    connect(btn3, &QPushButton::clicked, [=]() {
        QString mdp1 = newMdpEdit->text().trimmed();
        QString mdp2 = confirmEdit->text().trimmed();

        if (mdp1.isEmpty() || mdp2.isEmpty()) {
            err3->setText("❌ Veuillez remplir les deux champs.");
            return;
        }
        if (mdp1 != mdp2) {
            err3->setText("❌ Les mots de passe ne correspondent pas.");
            confirmEdit->setStyleSheet(
                "QLineEdit { border:2px solid #E53935; border-radius:10px;"
                "padding:10px; background:#FFEBEE; }");
            return;
        }
        if (mdp1.length() < 4) {
            err3->setText("❌ Mot de passe trop court (minimum 4 caractères).");
            return;
        }

        QString id = idEdit->text().trimmed();
        QSqlQuery q;
        q.prepare("UPDATE EMPLOYE SET MOT_DE_PASSE=:mdp WHERE ID_EMPLOYE=:id");
        q.bindValue(":mdp", mdp1);
        q.bindValue(":id",  id.toInt());

        if (q.exec() && q.numRowsAffected() > 0) {
            // Page succès
            stack->setCurrentIndex(3);
            stepLbl->setText("✅  Terminé !");
            stepBar->setValue(3);
            stepBar->setStyleSheet(R"(
                QProgressBar { background:#E0F0F5; border-radius:3px; border:none; }
                QProgressBar::chunk { background:#43A047; border-radius:3px; }
            )");
        } else {
            err3->setText("❌ Erreur lors de la mise à jour.");
        }
    });
    connect(newMdpEdit,  &QLineEdit::textChanged, [=]() { err3->setText(""); });
    connect(confirmEdit, &QLineEdit::textChanged, [=]() {
        err3->setText("");
        confirmEdit->setStyleSheet("");
    });

    connect(closeBtn, &QPushButton::clicked, dlg, &QDialog::close);

    dlg->exec();
    delete nomEmploye;
    delete dlg;
}
// ═════════════════════════════════════════════════════════════════
//  MÉTÉO
// ═════════════════════════════════════════════════════════════════
void MainWindow::fetchWeather()
{
    QNetworkAccessManager *nam = new QNetworkAccessManager(this);
    QUrl url("https://api.open-meteo.com/v1/forecast"
             "?latitude=36.82&longitude=10.30"
             "&current=temperature_2m,weathercode,windspeed_10m,winddirection_10m"
             "&windspeed_unit=kn&timezone=Africa%2FTunis");
    QNetworkReply *reply = nam->get(QNetworkRequest(url));
    connect(reply, &QNetworkReply::finished, this, [this, reply]() {
        reply->deleteLater();
        if (reply->error() != QNetworkReply::NoError) {
            weatherLabel->setText("⚠ Météo indisponible");
            return;
        }
        QJsonObject cur =
            QJsonDocument::fromJson(reply->readAll()).object()["current"].toObject();
        weatherLabel->setText(
            QString("%1 %2°C • Vent %3 kt")
                .arg(weatherIcon(cur["weathercode"].toInt()))
                .arg(cur["temperature_2m"].toDouble(), 0, 'f', 1)
                .arg(cur["windspeed_10m"].toDouble(),  0, 'f', 1));
    });
}

QString MainWindow::weatherIcon(int c) {
    if (c==0)              return "☀";
    if (c<=2)              return "⛅";
    if (c==3)              return "☁";
    if (c>=45 && c<=48)   return "🌫";
    if (c>=51 && c<=57)   return "🌦";
    if (c>=61 && c<=67)   return "🌧";
    if (c>=71 && c<=77)   return "❄";
    if (c>=80 && c<=82)   return "🌦";
    if (c>=95)             return "⛈";
    return "~";
}

QString MainWindow::weatherDesc(int c) {
    if (c==0)            return "Dégagé";
    if (c==1)            return "Peu nuageux";
    if (c==2)            return "Partiellement couvert";
    if (c==3)            return "Couvert";
    if (c>=45 && c<=48)  return "Brouillard";
    if (c>=51 && c<=57)  return "Bruine";
    if (c>=61 && c<=67)  return "Pluie";
    if (c>=71 && c<=77)  return "Neige";
    if (c>=80 && c<=82)  return "Averses";
    if (c>=95)           return "Orage";
    return "Variable";
}

QString MainWindow::windBeaufort(double k) {
    if (k<1)  return "Calme";
    if (k<4)  return "Très légère brise";
    if (k<7)  return "Légère brise";
    if (k<11) return "Petite brise";
    if (k<17) return "Jolie brise";
    if (k<22) return "Bonne brise";
    if (k<28) return "Vent frais";
    if (k<34) return "Grand frais";
    if (k<41) return "Coup de vent";
    return "Tempête";
}

QString MainWindow::windDirArrow(int deg) {
    const char* a[] = {"↓","↙","←","↖","↑","↗","→","↘"};
    return QString::fromUtf8(a[(int)((deg+22.5)/45.0)%8]);
}

// ═════════════════════════════════════════════════════════════════
//  EXPORT
// ═════════════════════════════════════════════════════════════════
void MainWindow::exporterEmployes()
{
    QString format = ui->comboBox_3->currentText().trimmed();

    if (format == "CSV") {
        QString fileName = QFileDialog::getSaveFileName(
            this, "Exporter en CSV", "employes.csv", "CSV (*.csv)");
        if (fileName.isEmpty()) return;
        QFile file(fileName);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier.");
            return;
        }
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        out << "ID,Nom,Num Licence,Téléphone,Email,Rôle\n";
        for (int row=0; row<model->rowCount(); ++row) {
            QStringList cols;
            for (int col=0; col<3; ++col) {
                QString val = model->data(model->index(row,col)).toString();
                if (val.contains(',') || val.contains('"'))
                    val = "\"" + val.replace("\"","\"\"") + "\"";
                cols << val;
            }
            QString contact = model->data(model->index(row,3)).toString();
            QStringList parts = contact.split("|");
            cols << (parts.size()>0 ? parts[0] : contact);
            cols << (parts.size()>1 ? parts[1] : "");
            cols << model->data(model->index(row,4)).toString();
            out << cols.join(",") << "\n";
        }
        file.close();
        QMessageBox::information(this, "Export CSV",
                                 QString("Export réussi : %1\n%2 employé(s).").arg(fileName).arg(model->rowCount()));

    } else if (format == "Excel") {
        QString fileName = QFileDialog::getSaveFileName(
            this, "Exporter en Excel", "employes.xlsx", "Excel (*.xlsx)");
        if (fileName.isEmpty()) return;
        QString csvFile = fileName.replace(".xlsx", ".csv");
        QFile fcsv(csvFile);
        if (!fcsv.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::critical(this, "Erreur", "Impossible d'ouvrir le fichier.");
            return;
        }
        QTextStream out(&fcsv);
        out.setEncoding(QStringConverter::Utf8);
        out << "ID\tNom\tNum Licence\tTéléphone\tEmail\tRôle\n";
        for (int row=0; row<model->rowCount(); ++row) {
            QStringList cols;
            for (int col=0; col<3; ++col)
                cols << model->data(model->index(row,col)).toString();
            QString contact = model->data(model->index(row,3)).toString();
            QStringList parts = contact.split("|");
            cols << (parts.size()>0 ? parts[0] : contact);
            cols << (parts.size()>1 ? parts[1] : "");
            cols << model->data(model->index(row,4)).toString();
            out << cols.join("\t") << "\n";
        }
        fcsv.close();
        QMessageBox::information(this, "Export Excel",
                                 QString("Export réussi : %1\n%2 employé(s).").arg(csvFile).arg(model->rowCount()));

    } else if (format == "PDF") {
        QString fileName = QFileDialog::getSaveFileName(
            this, "Exporter en PDF", "employes.pdf", "PDF (*.pdf)");
        if (fileName.isEmpty()) return;
        QString htmlFile = fileName.replace(".pdf", ".html");
        QFile file(htmlFile);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QMessageBox::critical(this, "Erreur", "Impossible de créer le fichier.");
            return;
        }
        QTextStream out(&file);
        out.setEncoding(QStringConverter::Utf8);
        out << "<!DOCTYPE html><html><head><meta charset='utf-8'><style>"
               "body{font-family:Arial;} table{border-collapse:collapse;width:100%;}"
               "th{background:#0288D1;color:white;padding:8px;}"
               "td{border:1px solid #ddd;padding:6px;} tr:nth-child(even){background:#f2f2f2;}"
               "</style></head><body>"
               "<h2>Liste des Employés — Port Management</h2>"
               "\\n<table border='1'>\\n<tr><th>ID</th><th>Nom</th><th>Num Licence</th>"
               "<th>Téléphone</th><th>Email</th><th>Rôle</th></tr>\\n";
        for (int row=0; row<model->rowCount(); ++row) {
            out << "<tr>";
            for (int col=0; col<3; ++col)
                out << "<td>" << model->data(model->index(row,col)).toString().toHtmlEscaped() << "</td>";
            QString contact = model->data(model->index(row,3)).toString();
            QStringList parts = contact.split("|");
            out << "<td>" << (parts.size()>0 ? parts[0] : contact).toHtmlEscaped() << "</td>";
            out << "<td>" << (parts.size()>1 ? parts[1] : "").toHtmlEscaped() << "</td>";
            out << "<td>" << model->data(model->index(row,4)).toString().toHtmlEscaped() << "</td>";
            out << "</tr>\\n";
        }
        out << "</table></body></html>";
        file.close();
        QMessageBox::information(this, "Export HTML/PDF",
                                 QString("Export réussi : %1\n%2 employé(s).").arg(htmlFile).arg(model->rowCount()));
    } else {
        QMessageBox::warning(this, "Format", "Veuillez choisir un format d'export.");
    }
}

// ═════════════════════════════════════════════════════════════════
//  DESTRUCTEUR
// ═════════════════════════════════════════════════════════════════
MainWindow::~MainWindow()
{
    delete employe;
    delete ui;
}
