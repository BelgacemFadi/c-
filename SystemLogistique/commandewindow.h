#ifndef COMMANDEWINDOW_H
#define COMMANDEWINDOW_H

#include <QMainWindow>
#include <QSqlQueryModel>
#include <QSqlQuery>
#include <QMessageBox>
#include <QDate>
#include <QFileDialog>
#include <QTextDocument>
#include <QPrinter>

namespace Ui {
class CommandeWindow;
}

class CommandeWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit CommandeWindow(QWidget *parent = nullptr);
    ~CommandeWindow();

    void loadLivreurs();                 // Populate livreur combobox
    void refreshTable();                 // Refresh tableView data
    void fillModifierFields(int row);   // Fill modifier inputs

private slots:
    void on_Beneficier_clicked();       // Go back to main window

    void on_Ajouter_clicked();          // Add new commande

    void on_le_modifier_btn_confirm_clicked(); // Update selected commande

    void on_le_research_btn_clicked();  // Search commandes

    void on_le_supprimer_btn_clicked(); // Delete selected row

    void on_le_modifier_btn_clicked();  // Go to "Modifier" tab and fill fields

    void on_le_modifier_btn_2_clicked(); // Generate PDF for selected row

    void logAction(const QString &action, const QString &details);
     void showCommandeStats();

private:
    Ui::CommandeWindow *ui;
    QSqlQueryModel *model;
};

#endif // COMMANDEWINDOW_H
