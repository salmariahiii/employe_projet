#include "connecion.h"
#include <QSqlError>
#include <QDebug>

Connection* Connection::p_instance = nullptr;

Connection::Connection()
{
    db = QSqlDatabase::addDatabase("QODBC");
}

Connection* Connection::instance()
{
    if (p_instance == nullptr) {
        p_instance = new Connection();
    }
    return p_instance;
}

bool Connection::createConnect()
{
    // ── Chaîne de connexion ODBC directe (sans DSN) ──────────────
    // On passe le driver Oracle + les credentials directement
    // sans passer par la source ODBC "test"
    db.setDatabaseName(
        "Driver={Oracle in XE};"
        "DBQ=XE;"
        "UID=salma;"
        "PWD=123456;"
        );

    // Vider userName / password Qt (déjà dans la chaîne DSN)
    db.setUserName("");
    db.setPassword("");

    qDebug() << "Tentative de connexion Oracle (DSN-less)...";
    qDebug() << "  ConnectionString: Driver={Oracle in XE}; DBQ=XE; UID=salma; PWD=***";

    if (db.open()) {
        qDebug() << "✓ Connexion Oracle réussie";
        return true;
    }

    // ── Fallback : essayer avec le DSN "test" ────────────────────
    qDebug() << "Échec DSN-less, tentative avec source ODBC 'test'...";
    db.setDatabaseName("test");
    db.setUserName("salma");
    db.setPassword("123456");

    if (db.open()) {
        qDebug() << "✓ Connexion Oracle via DSN 'test' réussie";
        return true;
    }

    // ── Fallback 2 : essayer QOCI (driver Oracle natif Qt) ───────
    qDebug() << "Tentative avec driver QOCI natif...";
    db = QSqlDatabase::addDatabase("QOCI", "oracle_conn");
    db.setHostName("localhost");
    db.setPort(1521);
    db.setDatabaseName("XE");
    db.setUserName("salma");
    db.setPassword("123456");

    if (db.open()) {
        qDebug() << "✓ Connexion Oracle via QOCI réussie";
        return true;
    }

    qDebug() << "✗ Toutes les tentatives ont échoué:";
    qDebug() << "  Erreur:" << db.lastError().text();
    return false;
}

void Connection::closeConnection()
{
    if (db.isOpen()) {
        db.close();
    }
}

Connection::~Connection()
{
    closeConnection();
}
