#include "livreur.h"
#include <QDebug>
#include <QDateTime>

// Constructors
Livreur::Livreur() : livraisons(0), disponibilite("disponible") {}

Livreur::Livreur(const QString &id_livreur, const QString &nom, const QString &prenom,
                 const QString &telephone, const QString &disponibilite, int livraisons)
    : id_livreur(id_livreur), nom(nom), prenom(prenom),
    telephone(telephone), disponibilite(disponibilite), livraisons(livraisons) {}

// Getters
QString Livreur::getIdLivreur() const { return id_livreur; }
QString Livreur::getNom() const { return nom; }
QString Livreur::getPrenom() const { return prenom; }
QString Livreur::getTelephone() const { return telephone; }
QString Livreur::getDisponibilite() const { return disponibilite; }
int Livreur::getLivraisons() const { return livraisons; }

// Setters
void Livreur::setIdLivreur(const QString &id) { id_livreur = id; }
void Livreur::setNom(const QString &n) { nom = n; }
void Livreur::setPrenom(const QString &p) { prenom = p; }
void Livreur::setTelephone(const QString &t) { telephone = t; }
void Livreur::setDisponibilite(const QString &d) { disponibilite = d; }
void Livreur::setLivraisons(int l) { livraisons = l; }

// Add


bool Livreur::ajouter() {

    if(id_livreur.isEmpty())
        id_livreur = "L" + QString::number(QDateTime::currentSecsSinceEpoch());

    QSqlQuery query;
    query.prepare("INSERT INTO livreur (ID_LIVREUR, NOM, PRENOM, TELEPHONE, DISPONIBILITE, LIVRAISONS) "
                  "VALUES (:id, :nom, :prenom, :telephone, :disponibilite, :livraisons)");
    query.bindValue(":id", id_livreur);
    query.bindValue(":nom", nom);
    query.bindValue(":prenom", prenom);
    query.bindValue(":telephone", telephone);
    query.bindValue(":disponibilite", disponibilite);
    query.bindValue(":livraisons", livraisons);
    return query.exec();
}


// Display
QSqlQueryModel* Livreur::afficher() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_LIVREUR, NOM, PRENOM, TELEPHONE, DISPONIBILITE, LIVRAISONS FROM livreur");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Livreur"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Nom"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Prénom"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Téléphone"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("Disponibilité"));
    model->setHeaderData(5, Qt::Horizontal, QObject::tr("Livraisons"));
    return model;
}

// Delete
bool Livreur::supprimer(const QString &id_livreur) {
    QSqlQuery query;
    query.prepare("DELETE FROM livreur WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    return query.exec();
}

// Modify
bool Livreur::modifier(const QString &id_livreur, const QString &n, const QString &p,
                       const QString &t, const QString &d) {
    QSqlQuery query;
    query.prepare("UPDATE livreur SET NOM = :nom, PRENOM = :prenom, TELEPHONE = :telephone, "
                  "DISPONIBILITE = :disponibilite WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    query.bindValue(":nom", n);
    query.bindValue(":prenom", p);
    query.bindValue(":telephone", t);
    query.bindValue(":disponibilite", d);
    return query.exec();
}

// Exists
bool Livreur::exists(const QString &id_livreur)  {
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM livreur WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

// Get all phone numbers
QList<QString> Livreur::getAllPhoneNumbers() {
    QList<QString> phones;
    QSqlQuery query("SELECT TELEPHONE FROM livreur");
    while(query.next()) {
        phones.append(query.value(0).toString());
    }
    return phones;
}

// Sort
QSqlQueryModel* Livreur::sortTable(const QString &sortColumn, bool ascending) {
    QSqlQueryModel* model = new QSqlQueryModel();
    QString queryStr = "SELECT ID_LIVREUR, NOM, PRENOM, TELEPHONE, DISPONIBILITE, LIVRAISONS FROM livreur";
    if (!sortColumn.isEmpty()) {
        queryStr += " ORDER BY " + sortColumn + (ascending ? " ASC" : " DESC");
    }
    model->setQuery(queryStr);
    return model;
}

// Increment deliveries
bool incrementLivraisons(const QString &id_livreur) {
    QSqlQuery query;
    query.prepare("UPDATE livreur SET LIVRAISONS = LIVRAISONS + 1 WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id_livreur);
    return query.exec();
}

// Display commandes for a livreur
QSqlQueryModel* Livreur::afficherCommandes(const QString &id) {
    QSqlQueryModel* model = new QSqlQueryModel();
    QSqlQuery query;
    query.prepare("SELECT ID_COMMANDE, DATE_COMMANDE, STATUT, MONTANT_TOTAL "
                  "FROM commande WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id);
    query.exec();
    model->setQuery(query);
    return model;
}

// Find livreur
Livreur Livreur::trouverLivreurParId(const QString &id) {
    QSqlQuery query;
    query.prepare("SELECT NOM, PRENOM, TELEPHONE, DISPONIBILITE, LIVRAISONS FROM livreur WHERE ID_LIVREUR = :id");
    query.bindValue(":id", id);

    if(!query.exec()) {
        qDebug() << "Error executing query";
        return Livreur();
    }

    if(query.next()) {
        Livreur l;
        l.setIdLivreur(id);
        l.setNom(query.value(0).toString());
        l.setPrenom(query.value(1).toString());
        l.setTelephone(query.value(2).toString());
        l.setDisponibilite(query.value(3).toString());
        l.setLivraisons(query.value(4).toInt());
        return l;
    } else {
        qDebug() << "No livreur found with ID:" << id;
        return Livreur();
    }
}
