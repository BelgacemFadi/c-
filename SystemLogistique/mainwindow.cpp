#include "mainwindow.h"
#include "./ui_mainwindow.h"
#include <QSqlQueryModel>
#include <QDebug>
#include <QDateTime>
#include <QFileDialog>
#include <QtCharts/QChartView>
#include <QtCharts/QPieSeries>
#include <QtCharts/QPieSlice>
#include <QVBoxLayout>
#include "commandewindow.h"
#include "qrcodegen/qrcodegen.hpp"

using namespace QtCharts;

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    refreshTable();

    // Connect tableView click to slot
    connect(ui->tableView, &QTableView::clicked, this, &MainWindow::on_tableView_clicked);
}

MainWindow::~MainWindow()
{
    delete ui;
}



// Refresh table from DB
void MainWindow::refreshTable() {
    Livreur l;
    ui->tableView->setModel(l.afficher());
    showLivreurStats();
}

void MainWindow::showLivreurStats() {
    int dispo = 0, indispo = 0;

    // Get data from DB
    QSqlQuery query("SELECT disponibilite, COUNT(*) FROM livreur GROUP BY disponibilite");
    while(query.next()) {
        QString status = query.value(0).toString();
        int count = query.value(1).toInt();
        if(status == "disponible") dispo = count;
        else indispo = count;
    }

    // Clear previous contents of the widget
    QLayout *oldLayout = ui->widget->layout();
    if(oldLayout != nullptr) {
        QLayoutItem *item;
        while((item = oldLayout->takeAt(0)) != nullptr) {
            if(QWidget *w = item->widget())
                delete w;  // delete the old chart widget
            delete item;
        }
        delete oldLayout;  // delete old layout
    }

    // Create pie chart
    QPieSeries *series = new QPieSeries();
    series->append("Disponible", dispo);
    series->append("Indisponible", indispo);

    // Slice styles
    QPieSlice *sliceDispo = series->slices().at(0);
    sliceDispo->setExploded(true);
    sliceDispo->setLabelVisible(true);
    sliceDispo->setBrush(Qt::green);

    QPieSlice *sliceIndispo = series->slices().at(1);
    sliceIndispo->setLabelVisible(true);
    sliceIndispo->setBrush(Qt::red);

    QChart *chart = new QChart();
    chart->addSeries(series);
    chart->setTitle("Statistiques des Livreurs");
    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    // Add new chartView
    QChartView *chartView = new QChartView(chart, ui->widget);
    chartView->setRenderHint(QPainter::Antialiasing);

    QVBoxLayout *layout = new QVBoxLayout(ui->widget);
    layout->addWidget(chartView);
    ui->widget->setLayout(layout);
}

// Capture clicked row
void MainWindow::on_tableView_clicked(const QModelIndex &index) {
    selectedRow = index.row();
    selectedId = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 0)).toString();
}

// Add livreur
QString generateId() {
    return "L" + QString::number(QDateTime::currentSecsSinceEpoch());
}

void MainWindow::on_Ajouter_clicked() {
    QString nom = ui->le_nom->text().trimmed();
    QString prenom = ui->le_prenom->text().trimmed();
    QString telephone = ui->le_telephone->text().trimmed();

    // Contrôle de saisie
    if(nom.isEmpty() || prenom.isEmpty() || telephone.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Tous les champs doivent être remplis.");
        return;
    }

    // Vérifier que le téléphone contient uniquement des chiffres
    QRegExp regex("^[0-9]{8}$");
    if(!regex.exactMatch(telephone)) {
        QMessageBox::warning(this, "Erreur", "Le numéro de téléphone doit contenir uniquement des chiffres (8).");
        return;
    }

    // Créer l'objet Livreur
    Livreur l("", nom, prenom, telephone, "disponible", 0);

    // Tentative d'ajout
    if(l.ajouter()) {
        QMessageBox::information(this, "Succès", "Livreur ajouté !");
        refreshTable();

        // Reset des champs après ajout
        ui->le_nom->clear();
        ui->le_prenom->clear();
        ui->le_telephone->clear();
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible d'ajouter le livreur.");
    }
}

// Search
void MainWindow::on_le_research_btn_clicked() {
    QString input = ui->le_input_research->text();
    QString column;
    QString combo = ui->le_comboBox->currentText();

    if(combo == "Nom") column = "NOM";
    else if(combo == "Prenom") column = "PRENOM";
    else if(combo == "Telephone") column = "TELEPHONE";


    if(!column.isEmpty() && !input.isEmpty()){
        QSqlQueryModel *model = new QSqlQueryModel();
        model->setQuery("SELECT ID_LIVREUR, NOM, PRENOM, TELEPHONE, DISPONIBILITE, LIVRAISONS FROM livreur WHERE " + column + " LIKE '%" + input + "%'");
        ui->tableView->setModel(model);
    }else{
        refreshTable();
    }
}

// Delete
void MainWindow::on_le_supprimer_btn_clicked() {
    if(selectedRow < 0) return;

    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Confirmer suppression", "Voulez-vous vraiment supprimer ce livreur ?", QMessageBox::Yes | QMessageBox::No);

    if(reply == QMessageBox::Yes){
        Livreur l;
        if(l.supprimer(selectedId)){
            QMessageBox::information(this, "Succès", "Livreur supprimé !");
            refreshTable();
            selectedRow = -1;
        } else {
            QMessageBox::warning(this, "Erreur", "Impossible de supprimer.");
        }
    }
}

// Switch tab to Modifier and fill fields
void MainWindow::on_le_modifier_btn_clicked() {
    if(selectedRow < 0) return;

    ui->QTabBar->setCurrentIndex(2); // Third tab 'Modifier'

    ui->le_id_modifier->setText(ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 0)).toString());
    ui->le_nom_modifier->setText(ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 1)).toString());
    ui->le_prenom_modifier->setText(ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 2)).toString());
    ui->le_telephone_modifier->setText(ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 3)).toString());
}

// Print PDF of selected row
void MainWindow::on_le_modifier_btn_2_clicked() {
    if(selectedRow < 0) return;

    QString id = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 0)).toString();
    QString nom = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 1)).toString();
    QString prenom = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 2)).toString();
    QString telephone = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 3)).toString();

    // Ask user where to save PDF
    QString filePath = QFileDialog::getSaveFileName(this,
                                                    "Enregistrer le PDF",
                                                    "livreur_" + id + ".pdf",
                                                    "PDF Files (*.pdf)");

    if(filePath.isEmpty()) return; // User cancelled

    // Modern styled HTML
    QString html = QString(
                       "<html>"
                       "<head>"
                       "<style>"
                       "body { font-family: 'Segoe UI', Arial, sans-serif; background: #f4f6f9; padding: 20px; }"
                       "h1 { color: #2c3e50; text-align: center; border-bottom: 2px solid #3498db; padding-bottom: 10px; }"
                       ".info { margin: 20px auto; width: 80%%; border-collapse: collapse; }"
                       ".info td { padding: 12px 15px; border: 1px solid #ddd; font-size: 14px; }"
                       ".info tr:nth-child(even) { background: #f9f9f9; }"
                       ".info tr:hover { background: #eaf2f8; }"
                       ".label { font-weight: bold; color: #34495e; width: 150px; }"
                       "</style>"
                       "</head>"
                       "<body>"
                       "<h1>Fiche Livreur</h1>"
                       "<table class='info'>"
                       "<tr><td class='label'>ID</td><td>%1</td></tr>"
                       "<tr><td class='label'>Nom</td><td>%2</td></tr>"
                       "<tr><td class='label'>Prénom</td><td>%3</td></tr>"
                       "<tr><td class='label'>Téléphone</td><td>%4</td></tr>"
                       "</table>"
                       "<p style='text-align:center; margin-top:30px; font-size:12px; color:#7f8c8d;'>"
                       "Document généré automatiquement - %5"
                       "</p>"
                       "</body>"
                       "</html>"
                       ).arg(id, nom, prenom, telephone, QDateTime::currentDateTime().toString("dd/MM/yyyy hh:mm"));

    QTextDocument doc;
    doc.setHtml(html);

    QPrinter printer(QPrinter::HighResolution);
    printer.setOutputFormat(QPrinter::PdfFormat);
    printer.setOutputFileName(filePath);

    doc.print(&printer);

    QMessageBox::information(this, "PDF généré", "PDF enregistré avec succès !");
}


// Confirm modification
void MainWindow::on_le_modifier_btn_confirm_clicked() {
    QString id = ui->le_id_modifier->text().trimmed();
    QString nom = ui->le_nom_modifier->text().trimmed();
    QString prenom = ui->le_prenom_modifier->text().trimmed();
    QString telephone = ui->le_telephone_modifier->text().trimmed();

    // Contrôle de saisie
    if(id.isEmpty() || nom.isEmpty() || prenom.isEmpty() || telephone.isEmpty()) {
        QMessageBox::warning(this, "Erreur", "Tous les champs doivent être remplis.");
        return;
    }

    // Vérifier que le téléphone contient uniquement des chiffres
    QRegExp regex("^[0-9]{8}$");
    if(!regex.exactMatch(telephone)) {
        QMessageBox::warning(this, "Erreur", "Le numéro de téléphone doit contenir uniquement des chiffres (8).");
        return;
    }

    Livreur l;
    if(l.modifier(id, nom, prenom, telephone, "disponible")) { // ou valeur de disponibilité réelle
        QMessageBox::information(this, "Succès", "Livreur modifié !");
        refreshTable();

        // Reset des champs après modification
        ui->le_id_modifier->clear();
        ui->le_nom_modifier->clear();
        ui->le_prenom_modifier->clear();
        ui->le_telephone_modifier->clear();
    } else {
        QMessageBox::warning(this, "Erreur", "Impossible de modifier.");
    }
}


void MainWindow::on_Restauration_clicked()
{
    CommandeWindow *cmdWindow = new CommandeWindow();
    cmdWindow->show();
    this->hide();
}


void MainWindow::on_le_qr_code_clicked()
{

    if(selectedRow < 0) return;

    QString id = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 0)).toString();
    QString nom = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 1)).toString();
    QString prenom = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 2)).toString();
    QString telephone = ui->tableView->model()->data(ui->tableView->model()->index(selectedRow, 3)).toString();

    std::string text = ("ID: " + id + "\nNom: " + nom + "\nPrenom: " + prenom + "\nTelephone: " + telephone).toStdString();
    qrcodegen::QrCode qr0 = qrcodegen::QrCode::encodeText(text.c_str(), qrcodegen::QrCode::Ecc::MEDIUM);

    int size = qr0.getSize();
    QImage image(size, size, QImage::Format_RGB32);
    image.fill(Qt::white);

    for (int y = 0; y < size; y++) {
        for (int x = 0; x < size; x++) {
            if (qr0.getModule(x, y))
                image.setPixel(x, y, qRgb(0,0,0));
        }
    }

    // Create new window
    QWidget *qrWindow = new QWidget;
    qrWindow->setWindowTitle("QR Code");
    qrWindow->resize(300, 300);

    QLabel *label = new QLabel(qrWindow);
    label->setPixmap(QPixmap::fromImage(image).scaled(280,280));
    label->setScaledContents(true);

    QVBoxLayout *layout = new QVBoxLayout(qrWindow);
    layout->addWidget(label);
    qrWindow->setLayout(layout);

    qrWindow->show();
}

