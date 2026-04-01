/********************************************************************************
** Form generated from reading UI file 'mainwindow.ui'
**
** Created by: Qt User Interface Compiler version 6.10.2
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_MAINWINDOW_H
#define UI_MAINWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QCommandLinkButton>
#include <QtWidgets/QGroupBox>
#include <QtWidgets/QHBoxLayout>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_MainWindow
{
public:
    QWidget *centralwidget;
    QTabWidget *tabWidget;
    QWidget *tab;
    QComboBox *comboBox_3;
    QPushButton *pushButton_11;
    QPushButton *pushButton_10;
    QGroupBox *groupBox;
    QCommandLinkButton *commandLinkButton_8;
    QCommandLinkButton *commandLinkButton_7;
    QCommandLinkButton *commandLinkButton_9;
    QCommandLinkButton *commandLinkButton_6;
    QCommandLinkButton *commandLinkButton_10;
    QGroupBox *groupBox_3;
    QHBoxLayout *horizontalLayout_7;
    QTableView *tableView;
    QGroupBox *groupBox_2;
    QLineEdit *lineEdit_5;
    QComboBox *comboBox;
    QLabel *label_5;
    QLabel *label_6;
    QLineEdit *lineEdit_2;
    QLineEdit *lineEdit_3;
    QLabel *label_3;
    QLabel *label_4;
    QLabel *label;
    QLineEdit *lineEdit;
    QLabel *label_2;
    QLineEdit *lineEdit_4;
    QPushButton *pushButton_2;
    QPushButton *pushButton;
    QPushButton *pushButton_3;
    QLineEdit *lineEdit_7;
    QComboBox *comboBox_2;
    QComboBox *comboBox_5;
    QLineEdit *lineEdit_6;
    QPushButton *pushButton_4;
    QLabel *label_7;
    QPushButton *pushButton_5;
    QLabel *label_8;
    QComboBox *comboBox_4;
    QPushButton *pushButton_6;
    QPushButton *pushButton_7;
    QWidget *Authentification;
    QWidget *tab_5;
    QWidget *tab_2;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *MainWindow)
    {
        if (MainWindow->objectName().isEmpty())
            MainWindow->setObjectName("MainWindow");
        MainWindow->resize(1632, 926);
        centralwidget = new QWidget(MainWindow);
        centralwidget->setObjectName("centralwidget");
        tabWidget = new QTabWidget(centralwidget);
        tabWidget->setObjectName("tabWidget");
        tabWidget->setGeometry(QRect(-10, 0, 1631, 841));
        tab = new QWidget();
        tab->setObjectName("tab");
        comboBox_3 = new QComboBox(tab);
        comboBox_3->addItem(QString());
        comboBox_3->addItem(QString());
        comboBox_3->addItem(QString());
        comboBox_3->setObjectName("comboBox_3");
        comboBox_3->setGeometry(QRect(1110, 670, 241, 21));
        pushButton_11 = new QPushButton(tab);
        pushButton_11->setObjectName("pushButton_11");
        pushButton_11->setGeometry(QRect(860, 670, 121, 29));
        pushButton_10 = new QPushButton(tab);
        pushButton_10->setObjectName("pushButton_10");
        pushButton_10->setGeometry(QRect(990, 670, 111, 29));
        groupBox = new QGroupBox(tab);
        groupBox->setObjectName("groupBox");
        groupBox->setGeometry(QRect(0, 10, 221, 761));
        commandLinkButton_8 = new QCommandLinkButton(groupBox);
        commandLinkButton_8->setObjectName("commandLinkButton_8");
        commandLinkButton_8->setGeometry(QRect(10, 220, 201, 41));
        commandLinkButton_7 = new QCommandLinkButton(groupBox);
        commandLinkButton_7->setObjectName("commandLinkButton_7");
        commandLinkButton_7->setGeometry(QRect(10, 120, 187, 41));
        commandLinkButton_9 = new QCommandLinkButton(groupBox);
        commandLinkButton_9->setObjectName("commandLinkButton_9");
        commandLinkButton_9->setGeometry(QRect(10, 320, 201, 41));
        commandLinkButton_9->setCheckable(true);
        commandLinkButton_9->setChecked(true);
        commandLinkButton_6 = new QCommandLinkButton(groupBox);
        commandLinkButton_6->setObjectName("commandLinkButton_6");
        commandLinkButton_6->setGeometry(QRect(10, 30, 201, 51));
        commandLinkButton_10 = new QCommandLinkButton(groupBox);
        commandLinkButton_10->setObjectName("commandLinkButton_10");
        commandLinkButton_10->setGeometry(QRect(10, 420, 187, 41));
        groupBox_3 = new QGroupBox(tab);
        groupBox_3->setObjectName("groupBox_3");
        groupBox_3->setGeometry(QRect(720, 180, 721, 481));
        QFont font;
        font.setBold(true);
        groupBox_3->setFont(font);
        horizontalLayout_7 = new QHBoxLayout(groupBox_3);
        horizontalLayout_7->setObjectName("horizontalLayout_7");
        tableView = new QTableView(groupBox_3);
        tableView->setObjectName("tableView");

        horizontalLayout_7->addWidget(tableView);

        groupBox_2 = new QGroupBox(tab);
        groupBox_2->setObjectName("groupBox_2");
        groupBox_2->setGeometry(QRect(230, 10, 481, 651));
        QFont font1;
        font1.setPointSize(9);
        font1.setBold(true);
        groupBox_2->setFont(font1);
        groupBox_2->setStyleSheet(QString::fromUtf8(""));
        lineEdit_5 = new QLineEdit(groupBox_2);
        lineEdit_5->setObjectName("lineEdit_5");
        lineEdit_5->setGeometry(QRect(100, 490, 211, 16));
        comboBox = new QComboBox(groupBox_2);
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->addItem(QString());
        comboBox->setObjectName("comboBox");
        comboBox->setGeometry(QRect(100, 400, 181, 16));
        comboBox->setEditable(true);
        label_5 = new QLabel(groupBox_2);
        label_5->setObjectName("label_5");
        label_5->setGeometry(QRect(10, 400, 63, 20));
        label_5->setFont(font1);
        label_6 = new QLabel(groupBox_2);
        label_6->setObjectName("label_6");
        label_6->setGeometry(QRect(10, 480, 121, 41));
        label_6->setFont(font1);
        lineEdit_2 = new QLineEdit(groupBox_2);
        lineEdit_2->setObjectName("lineEdit_2");
        lineEdit_2->setGeometry(QRect(100, 270, 151, 16));
        lineEdit_3 = new QLineEdit(groupBox_2);
        lineEdit_3->setObjectName("lineEdit_3");
        lineEdit_3->setGeometry(QRect(110, 170, 131, 16));
        label_3 = new QLabel(groupBox_2);
        label_3->setObjectName("label_3");
        label_3->setGeometry(QRect(10, 170, 101, 20));
        label_4 = new QLabel(groupBox_2);
        label_4->setObjectName("label_4");
        label_4->setGeometry(QRect(10, 270, 63, 20));
        label = new QLabel(groupBox_2);
        label->setObjectName("label");
        label->setGeometry(QRect(10, 60, 101, 31));
        lineEdit = new QLineEdit(groupBox_2);
        lineEdit->setObjectName("lineEdit");
        lineEdit->setGeometry(QRect(100, 60, 113, 21));
        label_2 = new QLabel(groupBox_2);
        label_2->setObjectName("label_2");
        label_2->setGeometry(QRect(270, 60, 63, 31));
        lineEdit_4 = new QLineEdit(groupBox_2);
        lineEdit_4->setObjectName("lineEdit_4");
        lineEdit_4->setGeometry(QRect(320, 60, 131, 21));
        pushButton_2 = new QPushButton(groupBox_2);
        pushButton_2->setObjectName("pushButton_2");
        pushButton_2->setGeometry(QRect(10, 570, 121, 29));
        pushButton_2->setFont(font1);
        pushButton = new QPushButton(groupBox_2);
        pushButton->setObjectName("pushButton");
        pushButton->setGeometry(QRect(160, 570, 121, 29));
        pushButton->setFont(font1);
        pushButton_3 = new QPushButton(groupBox_2);
        pushButton_3->setObjectName("pushButton_3");
        pushButton_3->setGeometry(QRect(320, 570, 121, 29));
        pushButton_3->setFont(font1);
        lineEdit_7 = new QLineEdit(groupBox_2);
        lineEdit_7->setObjectName("lineEdit_7");
        lineEdit_7->setGeometry(QRect(100, 330, 113, 16));
        comboBox_2 = new QComboBox(tab);
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->addItem(QString());
        comboBox_2->setObjectName("comboBox_2");
        comboBox_2->setGeometry(QRect(790, 100, 271, 16));
        comboBox_5 = new QComboBox(tab);
        comboBox_5->addItem(QString());
        comboBox_5->addItem(QString());
        comboBox_5->addItem(QString());
        comboBox_5->addItem(QString());
        comboBox_5->addItem(QString());
        comboBox_5->addItem(QString());
        comboBox_5->setObjectName("comboBox_5");
        comboBox_5->setGeometry(QRect(730, 30, 141, 21));
        lineEdit_6 = new QLineEdit(tab);
        lineEdit_6->setObjectName("lineEdit_6");
        lineEdit_6->setGeometry(QRect(890, 30, 361, 21));
        pushButton_4 = new QPushButton(tab);
        pushButton_4->setObjectName("pushButton_4");
        pushButton_4->setGeometry(QRect(1360, 670, 121, 29));
        pushButton_4->setFont(font1);
        label_7 = new QLabel(tab);
        label_7->setObjectName("label_7");
        label_7->setGeometry(QRect(740, 100, 91, 31));
        pushButton_5 = new QPushButton(tab);
        pushButton_5->setObjectName("pushButton_5");
        pushButton_5->setGeometry(QRect(1280, 100, 131, 16));
        label_8 = new QLabel(tab);
        label_8->setObjectName("label_8");
        label_8->setGeometry(QRect(1100, 110, 63, 20));
        comboBox_4 = new QComboBox(tab);
        comboBox_4->addItem(QString());
        comboBox_4->addItem(QString());
        comboBox_4->setObjectName("comboBox_4");
        comboBox_4->setGeometry(QRect(1150, 100, 111, 16));
        pushButton_6 = new QPushButton(tab);
        pushButton_6->setObjectName("pushButton_6");
        pushButton_6->setGeometry(QRect(1280, 30, 211, 21));
        pushButton_7 = new QPushButton(tab);
        pushButton_7->setObjectName("pushButton_7");
        pushButton_7->setGeometry(QRect(730, 670, 121, 29));
        tabWidget->addTab(tab, QString());
        Authentification = new QWidget();
        Authentification->setObjectName("Authentification");
        tabWidget->addTab(Authentification, QString());
        tab_5 = new QWidget();
        tab_5->setObjectName("tab_5");
        tabWidget->addTab(tab_5, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName("tab_2");
        tabWidget->addTab(tab_2, QString());
        MainWindow->setCentralWidget(centralwidget);
        menubar = new QMenuBar(MainWindow);
        menubar->setObjectName("menubar");
        menubar->setGeometry(QRect(0, 0, 1632, 26));
        MainWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(MainWindow);
        statusbar->setObjectName("statusbar");
        MainWindow->setStatusBar(statusbar);

        retranslateUi(MainWindow);

        tabWidget->setCurrentIndex(0);
        comboBox_3->setCurrentIndex(-1);


        QMetaObject::connectSlotsByName(MainWindow);
    } // setupUi

    void retranslateUi(QMainWindow *MainWindow)
    {
        MainWindow->setWindowTitle(QCoreApplication::translate("MainWindow", "MainWindow", nullptr));
        comboBox_3->setItemText(0, QCoreApplication::translate("MainWindow", "PDF", nullptr));
        comboBox_3->setItemText(1, QCoreApplication::translate("MainWindow", "Excel", nullptr));
        comboBox_3->setItemText(2, QCoreApplication::translate("MainWindow", "CSV", nullptr));

        comboBox_3->setCurrentText(QString());
        comboBox_3->setPlaceholderText(QCoreApplication::translate("MainWindow", "Choisissez le format d'export", nullptr));
        pushButton_11->setText(QCoreApplication::translate("MainWindow", "\360\237\223\212Statistiques", nullptr));
        pushButton_10->setText(QCoreApplication::translate("MainWindow", "Exporter", nullptr));
        groupBox->setTitle(QCoreApplication::translate("MainWindow", "Menu", nullptr));
        commandLinkButton_8->setText(QCoreApplication::translate("MainWindow", "Gestion des emplacements ", nullptr));
        commandLinkButton_7->setText(QCoreApplication::translate("MainWindow", "Gestion des quais", nullptr));
        commandLinkButton_9->setText(QCoreApplication::translate("MainWindow", "Gestion des employ\303\251s", nullptr));
        commandLinkButton_6->setText(QCoreApplication::translate("MainWindow", "Gestion des bateaux", nullptr));
        commandLinkButton_10->setText(QCoreApplication::translate("MainWindow", "Gestion des sorties", nullptr));
        groupBox_3->setTitle(QCoreApplication::translate("MainWindow", "Liste des employ\303\251s", nullptr));
        groupBox_2->setTitle(QCoreApplication::translate("MainWindow", "Formulaire des employ\303\251s", nullptr));
        lineEdit_5->setPlaceholderText(QCoreApplication::translate("MainWindow", "mot de passe", nullptr));
        comboBox->setItemText(0, QCoreApplication::translate("MainWindow", "Administration", nullptr));
        comboBox->setItemText(1, QCoreApplication::translate("MainWindow", "Responsable RH", nullptr));
        comboBox->setItemText(2, QCoreApplication::translate("MainWindow", "Employ\303\251", nullptr));

        comboBox->setCurrentText(QCoreApplication::translate("MainWindow", "S\303\251l\303\251ctionner", nullptr));
        comboBox->setPlaceholderText(QCoreApplication::translate("MainWindow", "s\303\251l\303\251ctionner", nullptr));
        label_5->setText(QCoreApplication::translate("MainWindow", "R\303\264le:", nullptr));
        label_6->setText(QCoreApplication::translate("MainWindow", "Mot de passe:", nullptr));
        lineEdit_2->setPlaceholderText(QCoreApplication::translate("MainWindow", "Entrez votre t\303\251lephone ", nullptr));
        lineEdit_3->setPlaceholderText(QCoreApplication::translate("MainWindow", "Entrez le num\303\251ro", nullptr));
        label_3->setText(QCoreApplication::translate("MainWindow", "Num_license:", nullptr));
        label_4->setText(QCoreApplication::translate("MainWindow", "Contact:", nullptr));
        label->setText(QCoreApplication::translate("MainWindow", "ID employ\303\251:", nullptr));
        lineEdit->setPlaceholderText(QCoreApplication::translate("MainWindow", "Entrer votre ID", nullptr));
        label_2->setText(QCoreApplication::translate("MainWindow", "Nom:", nullptr));
        lineEdit_4->setPlaceholderText(QCoreApplication::translate("MainWindow", "Entrer votre nom", nullptr));
        pushButton_2->setText(QCoreApplication::translate("MainWindow", "\342\236\225Ajouter", nullptr));
        pushButton->setText(QCoreApplication::translate("MainWindow", "\342\234\217\357\270\217Modifier", nullptr));
        pushButton_3->setText(QCoreApplication::translate("MainWindow", "\360\237\227\221\357\270\217Supprimer", nullptr));
        lineEdit_7->setPlaceholderText(QCoreApplication::translate("MainWindow", "Entrez votre email", nullptr));
        comboBox_2->setItemText(0, QCoreApplication::translate("MainWindow", "ID employ\303\251", nullptr));
        comboBox_2->setItemText(1, QCoreApplication::translate("MainWindow", "Nom", nullptr));
        comboBox_2->setItemText(2, QCoreApplication::translate("MainWindow", "Num\303\251ro de licence", nullptr));
        comboBox_2->setItemText(3, QCoreApplication::translate("MainWindow", "Contact", nullptr));

        comboBox_2->setPlaceholderText(QCoreApplication::translate("MainWindow", "S\303\251lectionner", nullptr));
        comboBox_5->setItemText(0, QCoreApplication::translate("MainWindow", "Recherche par:", nullptr));
        comboBox_5->setItemText(1, QCoreApplication::translate("MainWindow", "ID employ\303\251", nullptr));
        comboBox_5->setItemText(2, QCoreApplication::translate("MainWindow", "Nom", nullptr));
        comboBox_5->setItemText(3, QCoreApplication::translate("MainWindow", "Num_license", nullptr));
        comboBox_5->setItemText(4, QCoreApplication::translate("MainWindow", "Contact", nullptr));
        comboBox_5->setItemText(5, QCoreApplication::translate("MainWindow", "Role", nullptr));

        lineEdit_6->setPlaceholderText(QCoreApplication::translate("MainWindow", "\360\237\224\216 Rechercher un employ\303\251", nullptr));
        pushButton_4->setText(QCoreApplication::translate("MainWindow", "\360\237\224\204Actualiser", nullptr));
        label_7->setText(QCoreApplication::translate("MainWindow", "Tri par :", nullptr));
        pushButton_5->setText(QCoreApplication::translate("MainWindow", "\360\237\224\274\360\237\224\275trier", nullptr));
        label_8->setText(QCoreApplication::translate("MainWindow", "Ordre :", nullptr));
        comboBox_4->setItemText(0, QCoreApplication::translate("MainWindow", "Croissant", nullptr));
        comboBox_4->setItemText(1, QCoreApplication::translate("MainWindow", "D\303\251croissant", nullptr));

        comboBox_4->setCurrentText(QCoreApplication::translate("MainWindow", "Croissant", nullptr));
        pushButton_6->setText(QCoreApplication::translate("MainWindow", "\360\237\224\216Appliquer le recherche", nullptr));
        pushButton_7->setText(QCoreApplication::translate("MainWindow", "\360\237\221\200Consulter", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab), QCoreApplication::translate("MainWindow", "Acceuil", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(Authentification), QCoreApplication::translate("MainWindow", "Authentification", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_5), QCoreApplication::translate("MainWindow", "Mot de passe oubli\303\251", nullptr));
        tabWidget->setTabText(tabWidget->indexOf(tab_2), QCoreApplication::translate("MainWindow", "Statistiques", nullptr));
    } // retranslateUi

};

namespace Ui {
    class MainWindow: public Ui_MainWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_MAINWINDOW_H
