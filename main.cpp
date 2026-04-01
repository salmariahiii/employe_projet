#include "mainwindow.h"
#include "connecion.h"
#include <QApplication>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>
#include <QMessageBox>

int main(int argc, char *argv[])
{
    QApplication a(argc, argv);

    qDebug() << "========================================";
    qDebug() << "=== VÉRIFICATION DES DRIVERS ===";
    qDebug() << "Drivers disponibles:" << QSqlDatabase::drivers();
    qDebug() << "========================================";

    // Tester avec QOCI
    if (QSqlDatabase::drivers().contains("QOCI")) {
        qDebug() << "Test QOCI...";
        QSqlDatabase testOci = QSqlDatabase::addDatabase("QOCI", "test_oci");
        testOci.setHostName("localhost");
        testOci.setPort(1521);
        testOci.setDatabaseName("test");
        testOci.setUserName("salma");
        testOci.setPassword("123456");

        if (testOci.open()) {
            qDebug() << "✓ QOCI fonctionne!";
            testOci.close();
        } else {
            qDebug() << "✗ QOCI échoue:" << testOci.lastError().text();
        }
        QSqlDatabase::removeDatabase("test_oci");
    } else {
        qDebug() << "✗ Driver QOCI non trouvé!";
        qDebug() << "Vous devez installer le plugin Oracle pour Qt.";
    }

    // Tester avec QODBC
    if (QSqlDatabase::drivers().contains("QODBC")) {
        qDebug() << "Test QODBC...";
        QSqlDatabase testOdbc = QSqlDatabase::addDatabase("QODBC", "test_odbc");
        testOdbc.setDatabaseName("test");
        testOdbc.setUserName("salma");
        testOdbc.setPassword("123456");

        if (testOdbc.open()) {
            qDebug() << "✓ QODBC fonctionne!";
            testOdbc.close();
        } else {
            qDebug() << "✗ QODBC échoue:" << testOdbc.lastError().text();
        }
        QSqlDatabase::removeDatabase("test_odbc");
    }

    qDebug() << "========================================";

    // Connexion principale
    if (!Connection::instance()->createConnect()) {
        QMessageBox::critical(nullptr, "Erreur de connexion",
                              "Impossible de se connecter à Oracle.\n\n"
                              "Solutions:\n"
                              "1. Vérifiez que la source ODBC 'test' est configurée (64-bit)\n"
                              "2. Vérifiez que l'utilisateur 'salma' existe dans Oracle\n"
                              "3. Vérifiez que le service Oracle est démarré\n"
                              "4. Installez le plugin QOCI pour Qt\n\n"
                              "Drivers disponibles: " + QSqlDatabase::drivers().join(", "));
        return -1;
    }

    qDebug() << "✓ Connexion Oracle réussie pour l'application";

    // Créer la table EMPLOYE
    QSqlQuery query;
    query.exec("BEGIN\n"
               "   EXECUTE IMMEDIATE 'CREATE TABLE EMPLOYE (\n"
               "       ID_EMPLOYE NUMBER PRIMARY KEY,\n"
               "       NOME VARCHAR2(100),\n"
               "       NUM_LICENSE VARCHAR2(50),\n"
               "       CONTACT VARCHAR2(100),\n"
               "       ROLE VARCHAR2(50),\n"
               "       MOT_DE_PASSE VARCHAR2(100))';\n"
               "EXCEPTION\n"
               "   WHEN OTHERS THEN\n"
               "      IF SQLCODE != -955 THEN RAISE; END IF;\n"
               "END;");

    // Vérifier les données
    query.exec("SELECT COUNT(*) FROM EMPLOYE");
    if (query.next() && query.value(0).toInt() == 0) {
        qDebug() << "Insertion des données de test...";

        // Remplacer les INSERT existants par :
        query.exec("INSERT INTO EMPLOYE (ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE) "
                   "VALUES (1, 'Administrateur', 'ADMIN001', 'admin@port.com', 'Administration', 'admin123')");
        query.exec("INSERT INTO EMPLOYE (ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE) "
                   "VALUES (2, 'Jean Dupont', 'RH2024', 'jean@rh.com', 'Responsable RH', 'rh123')");
        query.exec("INSERT INTO EMPLOYE (ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE) "
                   "VALUES (3, 'Marie Martin', 'EMP001', 'marie@email.com', 'Employé', 'emp123')");
        query.exec("INSERT INTO EMPLOYE (ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE) "
                   "VALUES (555, 'Salma Ben Ali', 'LIC555', 'salma@email.com', 'Administration', 'salma@$')");
        query.exec("INSERT INTO EMPLOYE (ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE) "
                   "VALUES (4, 'Pierre Durand', 'EMP002', 'pierre@email.com', 'Employé', 'pass789')");
        qDebug() << "✓ Données de test insérées";
    }

    // Afficher les utilisateurs
    query.exec("SELECT ID_EMPLOYE, NOME, ROLE FROM EMPLOYE");
    qDebug() << "=== UTILISATEURS DANS ORACLE ===";
    while (query.next()) {
        qDebug() << "ID:" << query.value(0).toInt()
        << "Nom:" << query.value(1).toString()
        << "Rôle:" << query.value(2).toString();
    }

    MainWindow w;
    w.show();

    return a.exec();
}
