#ifndef EMPLOYE_H
#define EMPLOYE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QSortFilterProxyModel>
#include <QMap>

class Employe
{
public:
    Employe();
    ~Employe();

    // Méthodes CRUD
    bool ajouter(int id, const QString& nom, const QString& licence,
                 const QString& contact, const QString& role, const QString& mdp);
    bool modifier(int id, const QString& nom, const QString& licence,
                  const QString& contact, const QString& role, const QString& mdp);
    bool supprimer(int id);
    bool supprimerParNom(const QString& nom);

    // Méthodes de recherche et affichage
    void rechercher(QSqlQueryModel* model, const QString& texte, const QString& colonne,
                    const QString& orderCol, const QString& orderDir);
    void rafraichirTable(QSqlQueryModel* model, const QString& orderCol, const QString& orderDir);
    bool existeId(int id);

    // Méthodes statistiques
    int getTotalEmployes();
    QMap<QString, int> getEmployesParRole();

    // Getters
    QString getNom(int id);
    QSqlQuery getEmployeDetails(int id);

    // Méthodes pour mot de passe oublié
    bool verifierIdentifiant(int id, QString &nom);
    bool verifierContact(const QString& nom, const QString& contact);
    bool reinitialiserMotDePasse(const QString& nom, const QString& nouveauMdp);
};

#endif // EMPLOYE_H
