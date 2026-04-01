#include "employe.h"
#include "connecion.h"
#include <QSqlError>
#include <QDebug>

Employe::Employe() {}

Employe::~Employe() {}

bool Employe::ajouter(int id, const QString& nom, const QString& licence,
                      const QString& contact, const QString& role, const QString& mdp)
{
    QSqlQuery query;
    query.prepare("INSERT INTO EMPLOYE(ID_EMPLOYE,NOME,NUM_LICENSE,CONTACT,ROLE,MOT_DE_PASSE) "
                  "VALUES(:id,:nom,:lic,:contact,:role,:mdp)");
    query.bindValue(":id", id);
    query.bindValue(":nom", nom);
    query.bindValue(":lic", licence);
    query.bindValue(":contact", contact);
    query.bindValue(":role", role);
    query.bindValue(":mdp", mdp);

    return query.exec();
}

bool Employe::modifier(int id, const QString& nom, const QString& licence,
                       const QString& contact, const QString& role, const QString& mdp)
{
    QSqlQuery query;
    query.prepare("UPDATE EMPLOYE SET NOME=:nom,NUM_LICENSE=:lic,CONTACT=:contact,"
                  "ROLE=:role,MOT_DE_PASSE=:mdp WHERE ID_EMPLOYE=:id");
    query.bindValue(":nom", nom);
    query.bindValue(":lic", licence);
    query.bindValue(":contact", contact);
    query.bindValue(":role", role);
    query.bindValue(":mdp", mdp);
    query.bindValue(":id", id);

    return query.exec() && query.numRowsAffected() > 0;
}

bool Employe::supprimer(int id)
{
    QSqlQuery query;
    query.prepare("DELETE FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    query.bindValue(":id", id);
    return query.exec() && query.numRowsAffected() > 0;
}

bool Employe::supprimerParNom(const QString& nom)
{
    QSqlQuery query;
    query.prepare("DELETE FROM EMPLOYE WHERE NOME=:nome");
    query.bindValue(":nome", nom);
    return query.exec() && query.numRowsAffected() > 0;
}

// Dans la fonction rafraichirTable, remplacer VARCHAR2 par TEXT
void Employe::rafraichirTable(QSqlQueryModel* model, const QString& orderCol, const QString& orderDir)
{
    QString safeCol = (orderCol == "ROLE") ? "\"ROLE\"" : orderCol;
    QString sql = QString("SELECT ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE "
                          "FROM EMPLOYE ORDER BY %1 %2").arg(safeCol, orderDir);

    model->setQuery(sql);

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Num Licence");
    model->setHeaderData(3, Qt::Horizontal, "Contact");
    model->setHeaderData(4, Qt::Horizontal, "Rôle");
    model->setHeaderData(5, Qt::Horizontal, "Mot de passe");
}

// Dans la fonction rechercher, remplacer VARCHAR2 par TEXT
void Employe::rechercher(QSqlQueryModel* model, const QString& texte, const QString& colonne,
                         const QString& orderCol, const QString& orderDir)
{
    QString t = texte;
    t.replace("'", "''");

    QString safeCol = (orderCol == "ROLE") ? "\"ROLE\"" : orderCol;
    QString whereClause;

    if (colonne == "ID employé") {
        whereClause = QString("CAST(ID_EMPLOYE AS TEXT) LIKE '%%%1%%'").arg(t);
    } else if (colonne == "Nom") {
        whereClause = QString("NOME LIKE '%%%1%%'").arg(t);
    } else if (colonne == "Num_license") {
        whereClause = QString("NUM_LICENSE LIKE '%%%1%%'").arg(t);
    } else if (colonne == "Contact") {
        whereClause = QString("CONTACT LIKE '%%%1%%'").arg(t);
    } else if (colonne == "Role") {
        whereClause = QString("ROLE LIKE '%%%1%%'").arg(t);
    } else {
        whereClause = QString("CAST(ID_EMPLOYE AS TEXT) LIKE '%%%1%%' "
                              "OR NOME LIKE '%%%1%%' "
                              "OR NUM_LICENSE LIKE '%%%1%%' "
                              "OR CONTACT LIKE '%%%1%%' "
                              "OR ROLE LIKE '%%%1%%'").arg(t);
    }

    QString sql = QString("SELECT ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE, MOT_DE_PASSE "
                          "FROM EMPLOYE WHERE %1 ORDER BY %2 %3").arg(whereClause, safeCol, orderDir);

    model->setQuery(sql);

    model->setHeaderData(0, Qt::Horizontal, "ID");
    model->setHeaderData(1, Qt::Horizontal, "Nom");
    model->setHeaderData(2, Qt::Horizontal, "Num Licence");
    model->setHeaderData(3, Qt::Horizontal, "Contact");
    model->setHeaderData(4, Qt::Horizontal, "Rôle");
    model->setHeaderData(5, Qt::Horizontal, "Mot de passe");
}

bool Employe::existeId(int id)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    query.bindValue(":id", id);
    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

int Employe::getTotalEmployes()
{
    QSqlQuery query;
    query.exec("SELECT COUNT(*) FROM EMPLOYE");
    return query.next() ? query.value(0).toInt() : 0;
}

QMap<QString, int> Employe::getEmployesParRole()
{
    QMap<QString, int> parRole;
    QSqlQuery query;
    query.exec("SELECT ROLE, COUNT(*) FROM EMPLOYE GROUP BY ROLE ORDER BY COUNT(*) DESC");
    while (query.next()) {
        parRole[query.value(0).toString()] = query.value(1).toInt();
    }
    return parRole;
}

QString Employe::getNom(int id)
{
    QSqlQuery query;
    query.prepare("SELECT NOME FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    query.bindValue(":id", id);
    return (query.exec() && query.next()) ? query.value(0).toString() : QString();
}

QSqlQuery Employe::getEmployeDetails(int id)
{
    QSqlQuery query;
    query.prepare("SELECT ID_EMPLOYE, NOME, NUM_LICENSE, CONTACT, ROLE FROM EMPLOYE WHERE ID_EMPLOYE=:id");
    query.bindValue(":id", id);
    query.exec();
    return query;
}

bool Employe::verifierIdentifiant(int id, QString &nom)
{
    QSqlQuery query;
    query.prepare("SELECT NOME FROM EMPLOYE WHERE ID_EMPLOYE = :id");
    query.bindValue(":id", id);

    if (query.exec() && query.next()) {
        nom = query.value(0).toString();
        return true;
    }
    return false;
}

bool Employe::verifierContact(const QString& nom, const QString& contact)
{
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM EMPLOYE WHERE NOME = :nom AND CONTACT = :contact");
    query.bindValue(":nom", nom);
    query.bindValue(":contact", contact);

    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

bool Employe::reinitialiserMotDePasse(const QString& nom, const QString& nouveauMdp)
{
    QSqlQuery query;
    query.prepare("UPDATE EMPLOYE SET MOT_DE_PASSE = :mdp WHERE NOME = :nom");
    query.bindValue(":mdp", nouveauMdp);
    query.bindValue(":nom", nom);

    return query.exec() && query.numRowsAffected() > 0;
}
