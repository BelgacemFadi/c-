#include "commandewindow.h"
#include "ui_commandewindow.h"
#include "mainwindow.h"
#include <QFile>
#include <QTextStream>
#include <QDateTime>
#include <QStandardItemModel>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QtCharts/QChartView>
#include <QVBoxLayout>
using namespace QtCharts;

CommandeWindow::CommandeWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::CommandeWindow)
{
    ui->setupUi(this);
    logAction("INIT", "Historique chargé");
    model = new QSqlQueryModel(this);

    loadLivreurs();
    refreshTable();
}

CommandeWindow::~CommandeWindow()
{
    delete ui;
}
void CommandeWindow::showCommandeStats()
{
    // Step 1: Prepare data (group commandes by montant ranges)
    int range1 = 0, range2 = 0, range3 = 0, range4 = 0;

    QSqlQuery query("SELECT montant_total FROM commande");
    while(query.next()) {
        double montant = query.value(0).toDouble();
        if(montant < 1000) range1++;
        else if(montant < 2000) range2++;
        else if(montant < 3000) range3++;
        else range4++;
    }

    // Step 2: Clear old chart if exists
    QLayout *oldLayout = ui->widget_mont->layout();
    if(oldLayout != nullptr) {
        QLayoutItem *item;
        while((item = oldLayout->takeAt(0)) != nullptr) {
            if(QWidget *w = item->widget())
                delete w;
            delete item;
        }
        delete oldLayout;
    }

    // Step 3: Build bar sets
    QBarSet *set = new QBarSet("Commandes");
    *set << range1 << range2 << range3 << range4;

    QBarSeries *series = new QBarSeries();
    series->append(set);

    // Step 4: Categories for X axis
    QStringList categories;
    categories << "<1000" << "1000-2000" << "2000-3000" << ">3000";

    QBarCategoryAxis *axisX = new QBarCategoryAxis();
    axisX->append(categories);

    // Step 5: Create chart
    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Répartition des Commandes par Montant");
    chart->setAnimationOptions(QChart::SeriesAnimations);

    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    QValueAxis *axisY = new QValueAxis();
    axisY->setTitleText("Nombre de commandes");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    // Step 6: Put chart in widget_mont
    QChartView *chartView = new QChartView(chart, ui->widget_mont);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *layout = new QVBoxLayout(ui->widget_mont);
    layout->addWidget(chartView);
    ui->widget_mont->setLayout(layout);
}

void CommandeWindow::loadLivreurs()
{
    QSqlQuery query("SELECT id_livreur, nom || ' ' || prenom FROM livreur");
    ui->le_livreur->clear();
    ui->le_livreur_modifier->clear();
    while (query.next()) {
        QString fullName = query.value(1).toString();
        QString id = query.value(0).toString();
        ui->le_livreur->addItem(fullName, id);
        ui->le_livreur_modifier->addItem(fullName, id);
    }
}

void CommandeWindow::refreshTable()
{
    model->setQuery("SELECT * FROM commande");
    ui->tableView->setModel(model);
}

// Go back to main window
void CommandeWindow::on_Beneficier_clicked()
{
    MainWindow *mainWin = new MainWindow();
    mainWin->show();
    this->hide();
}

// Add new commande
void CommandeWindow::on_Ajouter_clicked()
{
    QString idLivreur = ui->le_livreur->currentData().toString();
    double montant = ui->le_montant->text().toDouble();
    QDate date = ui->le_date->date();
    QString id = "c" + QString::number(QDateTime::currentSecsSinceEpoch());
    QSqlQuery query;
    query.prepare("INSERT INTO commande (ID_COMMANDE,id_livreur, montant_total, date_commande, statut) "
                  "VALUES (:id,:id_livreur, :montant, :date, 'en cours')");
    query.bindValue(":id_livreur", idLivreur);
    query.bindValue(":montant", montant);
    query.bindValue(":date", date);
    query.bindValue(":id", id);

    if(query.exec()) {
        QSqlQuery updateLivreur;
        updateLivreur.prepare("UPDATE livreur SET DISPONIBILITE = 'indisponible' WHERE ID_LIVREUR = :id");
        updateLivreur.bindValue(":id", idLivreur);
        updateLivreur.exec();
        QMessageBox::information(this, "Succès", "Commande ajoutée !");
        logAction("AJOUT", QString("Commande ajoutée: montant=%1, livreur=%2").arg(montant).arg(ui->le_livreur->currentText()));
        refreshTable();
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible d'ajouter la commande.");
    }
}

// Update selected commande
void CommandeWindow::on_le_modifier_btn_confirm_clicked()
{
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une commande !");
        return;
    }

    QString idCommande = ui->le_id_modifier->text();
    QString idLivreur = ui->le_livreur_modifier->currentData().toString();
    double montant = ui->le_montant_modifier->text().toDouble();
    QDate date = ui->le_date_modifier->date();
    QString statut = ui->le_comboBox->currentText();

    QSqlQuery query;
    query.prepare("UPDATE commande SET id_livreur=:id_livreur, montant_total=:montant, "
                  "date_commande=:date, statut=:statut WHERE id_commande=:id");
    query.bindValue(":id_livreur", idLivreur);
    query.bindValue(":montant", montant);
    query.bindValue(":date", date);
    query.bindValue(":statut", statut);
    query.bindValue(":id", idCommande);

    if(query.exec()) {
        QMessageBox::information(this, "Succès", "Commande modifiée !");
        logAction("MODIFICATION", QString("Commande #%1 modifiée: montant=%2, livreur=%3, statut=%4")
                                      .arg(idCommande).arg(montant).arg(ui->le_livreur_modifier->currentText()).arg(statut));
        refreshTable();
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de modifier la commande.");
    }
}

// Search commandes
void CommandeWindow::on_le_research_btn_clicked()
{
    QString text = ui->le_input_research->text();
    QString filterField = ui->le_comboBox->currentText(); // "Montant" or "Statut"

    QSqlQuery query;

    if (filterField == "Montant") {
        // Database column is MONTANT_TOTAL
        bool ok;
        double montant = text.toDouble(&ok);

        if (ok) {
            query.prepare("SELECT * FROM commande WHERE MONTANT_TOTAL = :montant");
            query.bindValue(":montant", montant);
        } else {
            QMessageBox::warning(this, "Erreur", "Veuillez entrer un montant valide.");
            return;
        }
    }
    else if (filterField == "Statut") {
        // Database column is STATUT
        query.prepare("SELECT * FROM commande WHERE STATUT LIKE :statut");
        query.bindValue(":statut", "%" + text + "%");
    }


    model->setQuery(query);
    ui->tableView->setModel(model);
}

// Delete selected row
void CommandeWindow::on_le_supprimer_btn_clicked()
{
    int row = ui->tableView->currentIndex().row();
    if (row < 0) {
        QMessageBox::warning(this, "Erreur", "Veuillez sélectionner une commande !");
        return;
    }

    QString id = model->index(row, 0).data().toString();
    // 1. Find the livreur and statut of this commande
    QString livreurId;
    QString statut;
    QSqlQuery q1;
    q1.prepare("SELECT id_livreur, statut FROM commande WHERE id_commande=:id");
    q1.bindValue(":id", id);
    if(q1.exec() && q1.next()) {
        livreurId = q1.value(0).toString();
        statut = q1.value(1).toString();
    }

    // 2. Delete the commande
    QSqlQuery query;
    query.prepare("DELETE FROM commande WHERE id_commande=:id");
    query.bindValue(":id", id);

    if(query.exec()) {
        // 3. If the commande was "en cours", free the livreur
        if(statut == "en cours" && !livreurId.isEmpty()) {
            QSqlQuery q2;
            q2.prepare("UPDATE livreur SET disponibilite='disponible' WHERE id_livreur=:id");
            q2.bindValue(":id", livreurId);
            q2.exec();
        }

        QMessageBox::information(this, "Succès", "Commande supprimée !");
        logAction("SUPPRESSION", QString("Commande #%1 supprimée").arg(id));
        refreshTable();
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de supprimer la commande.");
    }
}

// Fill modifier tab with selected row
void CommandeWindow::on_le_modifier_btn_clicked()
{
    int row = ui->tableView->currentIndex().row();
    if(row < 0) return;

    ui->le_id_modifier->setText(model->index(row, 0).data().toString());
    ui->le_livreur_modifier->setCurrentText(model->index(row, 1).data().toString());
    ui->le_date_modifier->setDate(model->index(row, 2).data().toDate());
    ui->le_montant_modifier->setText(model->index(row, 3).data().toString());
    ui->le_comboBox->setCurrentText(model->index(row, 4).data().toString());

    ui->QTabBar->setCurrentIndex(2); // Switch to "Modifier" tab
}

// Generate PDF for selected row
void CommandeWindow::on_le_modifier_btn_2_clicked()
{
    int row = ui->tableView->currentIndex().row();
    if(row < 0) return;

    QString id = model->index(row, 0).data().toString();
    QString livreur = model->index(row, 1).data().toString();
    QString date = model->index(row, 2).data().toString();
    QString montant = model->index(row, 3).data().toString();
    QString statut = model->index(row, 4).data().toString();

    QString fileName = QFileDialog::getSaveFileName(this, "Save PDF", "", "*.pdf");
    if(fileName.isEmpty()) return;

    QTextDocument doc;
    doc.setHtml(QString("<h1>Commande #%1</h1>"
                        "<p><b>Livreur:</b> %2</p>"
                        "<p><b>Date:</b> %3</p>"
                        "<p><b>Montant:</b> %4</p>"
                        "<p><b>Statut:</b> %5</p>")
                    .arg(id, livreur, date, montant, statut));

    QPrinter printer;
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(fileName);
    doc.print(&printer);
    QMessageBox::information(this, "Succès", "PDF généré !");
}


void CommandeWindow::logAction(const QString &action, const QString &details)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss");
    QString logLine = timestamp + " | " + action + " | " + details + "\n";

    // Save to historique.txt
    QFile file("historique.txt");
    if(file.open(QIODevice::Append | QIODevice::Text)) {
        QTextStream out(&file);
        out << logLine;
        file.close();
    }

    // Refresh tableView_historique
    QFile fileRead("historique.txt");
    QStringList lines;
    if(fileRead.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QTextStream in(&fileRead);
        while(!in.atEnd()) lines << in.readLine();
        fileRead.close();
    }

    QStandardItemModel *historyModel = new QStandardItemModel(lines.size(), 1, this);
    historyModel->setHeaderData(0, Qt::Horizontal, "Historique");
    for(int i=0; i<lines.size(); ++i) {
        historyModel->setItem(i, 0, new QStandardItem(lines[i]));
    }
    ui->tableView_historique->setModel(historyModel);
}
