#include "commande.h"
#include <QDebug>

// Constructors
Commande::Commande() : montant_total(0.0), statut("en cours") {}

Commande::Commande(const QString &id_commande, const QDate &date_commande,
                   const QString &statut, double montant_total,
                   const QString &id_livreur)
    : id_commande(id_commande), date_commande(date_commande),
    statut(statut), montant_total(montant_total), id_livreur(id_livreur) {}

// Getters
QString Commande::getIdCommande() const { return id_commande; }
QDate Commande::getDateCommande() const { return date_commande; }
QString Commande::getStatut() const { return statut; }
double Commande::getMontantTotal() const { return montant_total; }
QString Commande::getIdLivreur() const { return id_livreur; }

// Setters
void Commande::setIdCommande(const QString &id) { this->id_commande = id; }
void Commande::setDateCommande(const QDate &date) { this->date_commande = date; }
void Commande::setStatut(const QString &statut) { this->statut = statut; }
void Commande::setMontantTotal(double montant) { this->montant_total = montant; }
void Commande::setIdLivreur(const QString &id_livreur) { this->id_livreur = id_livreur; }

// Add
bool Commande::ajouter() {
    QSqlQuery query;
    query.prepare("INSERT INTO commande (ID_COMMANDE, DATE_COMMANDE, STATUT, MONTANT_TOTAL, ID_LIVREUR) "
                  "VALUES (:id, :date, :statut, :montant, :id_livreur)");
    query.bindValue(":id", id_commande);
    query.bindValue(":date", date_commande.toString("yyyy-MM-dd"));
    query.bindValue(":statut", statut);
    query.bindValue(":montant", montant_total);
    query.bindValue(":id_livreur", id_livreur);
    return query.exec();
}

// Display
QSqlQueryModel* Commande::afficher() {
    QSqlQueryModel* model = new QSqlQueryModel();
    model->setQuery("SELECT ID_COMMANDE, DATE_COMMANDE, STATUT, MONTANT_TOTAL, ID_LIVREUR FROM commande");
    model->setHeaderData(0, Qt::Horizontal, QObject::tr("ID Commande"));
    model->setHeaderData(1, Qt::Horizontal, QObject::tr("Date"));
    model->setHeaderData(2, Qt::Horizontal, QObject::tr("Statut"));
    model->setHeaderData(3, Qt::Horizontal, QObject::tr("Montant Total"));
    model->setHeaderData(4, Qt::Horizontal, QObject::tr("ID Livreur"));
    return model;
}

// Delete
bool Commande::supprimer(const QString &id) {
    QSqlQuery query;
    query.prepare("DELETE FROM commande WHERE ID_COMMANDE = :id");
    query.bindValue(":id", id);
    return query.exec();
}

// Modify
bool Commande::modifier(const QString &id, const QDate &date,
                        const QString &statut, double montant,
                        const QString &id_livreur) {
    QSqlQuery query;
    query.prepare("UPDATE commande SET DATE_COMMANDE = :date, STATUT = :statut, "
                  "MONTANT_TOTAL = :montant, ID_LIVREUR = :id_livreur "
                  "WHERE ID_COMMANDE = :id");
    query.bindValue(":id", id);
    query.bindValue(":date", date.toString("yyyy-MM-dd"));
    query.bindValue(":statut", statut);
    query.bindValue(":montant", montant);
    query.bindValue(":id_livreur", id_livreur);
    return query.exec();
}

// Exists
bool Commande::exists(const QString &id) {
    QSqlQuery query;
    query.prepare("SELECT COUNT(*) FROM commande WHERE ID_COMMANDE = :id");
    query.bindValue(":id", id);
    return query.exec() && query.next() && query.value(0).toInt() > 0;
}

// Sort
QSqlQueryModel* Commande::sortTable(const QString &sortColumn, bool ascending) {
    QSqlQueryModel* model = new QSqlQueryModel();
    QString queryStr = "SELECT ID_COMMANDE, DATE_COMMANDE, STATUT, MONTANT_TOTAL, ID_LIVREUR FROM commande";
    if (!sortColumn.isEmpty()) {
        queryStr += " ORDER BY " + sortColumn + (ascending ? " ASC" : " DESC");
    }
    model->setQuery(queryStr);
    return model;
}

// Search
QSqlQueryModel* Commande::rechercher(const QString &critere, const QString &valeur) {
    QSqlQueryModel* model = new QSqlQueryModel();
    QString queryStr = "SELECT ID_COMMANDE, DATE_COMMANDE, STATUT, MONTANT_TOTAL, ID_LIVREUR FROM commande WHERE "
                       + critere + " LIKE '%" + valeur + "%'";
    model->setQuery(queryStr);
    return model;
}

// Find
Commande Commande::trouverCommandeParId(const QString &id) {
    QSqlQuery query;
    query.prepare("SELECT DATE_COMMANDE, STATUT, MONTANT_TOTAL, ID_LIVREUR FROM commande WHERE ID_COMMANDE = :id");
    query.bindValue(":id", id);

    if (!query.exec()) {
        qDebug() << "Error executing query";
        return Commande();
    }

    if (query.next()) {
        Commande cmd;
        cmd.setIdCommande(id);
        cmd.setDateCommande(QDate::fromString(query.value(0).toString(), "yyyy-MM-dd"));
        cmd.setStatut(query.value(1).toString());
        cmd.setMontantTotal(query.value(2).toDouble());
        cmd.setIdLivreur(query.value(3).toString());
        return cmd;
    } else {
        qDebug() << "No commande found with ID:" << id;
        return Commande();
    }
}
