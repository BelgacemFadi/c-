#ifndef LIVREUR_H
#define LIVREUR_H

#include <QString>
#include <QSqlQuery>
#include <QSqlQueryModel>
#include <QList>

class Livreur {
private:
    QString id_livreur;   // Primary Key
    QString nom;
    QString prenom;
    QString telephone;
    QString disponibilite; // "disponible" / "indisponible"
    int livraisons;        // Number of deliveries (can be synced with Commande)

public:
    // Constructors
    Livreur();
    Livreur(const QString &id_livreur, const QString &nom, const QString &prenom,
            const QString &telephone, const QString &disponibilite, int livraisons);

    // Getters
    QString getIdLivreur() const;
    QString getNom() const;
    QString getPrenom() const;
    QString getTelephone() const;
    QString getDisponibilite() const;
    int getLivraisons() const;

    // Setters
    void setIdLivreur(const QString &id_livreur);
    void setNom(const QString &nom);
    void setPrenom(const QString &prenom);
    void setTelephone(const QString &telephone);
    void setDisponibilite(const QString &disponibilite);
    void setLivraisons(int livraisons);

    // CRUD
    bool ajouter();
    QSqlQueryModel* afficher();
    bool supprimer(const QString &id_livreur);
    bool modifier(const QString &id_livreur, const QString &n, const QString &p,
                  const QString &t, const QString &d);

    // Utilities
    bool exists(const QString &id_livreur);
    QList<QString> getAllPhoneNumbers();
    QSqlQueryModel* sortTable(const QString &sortColumn, bool ascending);
    bool incrementLivraisons(const QString &id_livreur);

    // Relations
    QSqlQueryModel* afficherCommandes(const QString &id_livreur);

    // Find livreur
    Livreur trouverLivreurParId(const QString &id_livreur);


};

#endif // LIVREUR_H

