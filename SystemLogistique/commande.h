#ifndef COMMANDE_H
#define COMMANDE_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QDate>

class Commande {
private:
    QString id_commande;    // Primary Key
    QDate date_commande;
    QString statut;         // "en cours", "livré", "annulé"
    double montant_total;
    QString id_livreur;     // Foreign Key → livreur.id_livreur

public:
    // Constructors
    Commande();
    Commande(const QString &id_commande, const QDate &date_commande,
             const QString &statut, double montant_total,
             const QString &id_livreur);

    // Getters
    QString getIdCommande() const;
    QDate getDateCommande() const;
    QString getStatut() const;
    double getMontantTotal() const;
    QString getIdLivreur() const;

    // Setters
    void setIdCommande(const QString &id);
    void setDateCommande(const QDate &date);
    void setStatut(const QString &statut);
    void setMontantTotal(double montant);
    void setIdLivreur(const QString &id_livreur);


    // CRUD
    bool ajouter();
    QSqlQueryModel* afficher();
    bool supprimer(const QString &id);
    bool modifier(const QString &id, const QDate &date,
                  const QString &statut, double montant,
                  const QString &id_livreur);

    // Utilities
    bool exists(const QString &id);
    QSqlQueryModel* sortTable(const QString &sortColumn, bool ascending);

    // Recherche multicritères
    QSqlQueryModel* rechercher(const QString &critere, const QString &valeur);

    // Trouver une commande
    Commande trouverCommandeParId(const QString &id);
};

#endif // COMMANDE_H
