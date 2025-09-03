#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QMessageBox>
#include <QTextDocument>
#include <QPrinter>
#include "livreur.h"

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void on_Ajouter_clicked();
    void on_le_research_btn_clicked();
    void on_le_supprimer_btn_clicked();
    void on_le_modifier_btn_clicked();
    void on_le_modifier_btn_2_clicked();
    void on_le_modifier_btn_confirm_clicked();
    void on_tableView_clicked(const QModelIndex &index); // for row selection
    void showLivreurStats();

    void on_Restauration_clicked();

    void on_le_qr_code_clicked();

private:
    Ui::MainWindow *ui;
    int selectedRow = -1; // stores clicked row
    QString selectedId;   // stores ID of selected row

    void refreshTable();
};

#endif // MAINWINDOW_H
