/********************************************************************************
** Form generated from reading UI file 'commandewindow.ui'
**
** Created by: Qt User Interface Compiler version 5.15.19
**
** WARNING! All changes made in this file will be lost when recompiling UI file!
********************************************************************************/

#ifndef UI_COMMANDEWINDOW_H
#define UI_COMMANDEWINDOW_H

#include <QtCore/QVariant>
#include <QtWidgets/QApplication>
#include <QtWidgets/QComboBox>
#include <QtWidgets/QDateEdit>
#include <QtWidgets/QHeaderView>
#include <QtWidgets/QLabel>
#include <QtWidgets/QLineEdit>
#include <QtWidgets/QMainWindow>
#include <QtWidgets/QMenuBar>
#include <QtWidgets/QPushButton>
#include <QtWidgets/QStatusBar>
#include <QtWidgets/QTabWidget>
#include <QtWidgets/QTableView>
#include <QtWidgets/QWidget>

QT_BEGIN_NAMESPACE

class Ui_CommandeWindow
{
public:
    QWidget *centralwidget;
    QLabel *label;
    QLabel *Logo;
    QPushButton *Beneficier;
    QPushButton *Logout;
    QPushButton *Restauration;
    QTabWidget *QTabBar;
    QWidget *QTabBarPage1_2;
    QLabel *CIN;
    QLabel *Prenom;
    QLabel *Date;
    QLabel *label_5;
    QLabel *CIN_3;
    QLineEdit *le_montant;
    QPushButton *Ajouter;
    QLabel *Prenom_4;
    QComboBox *le_livreur;
    QDateEdit *le_date;
    QWidget *Afficher;
    QPushButton *BouttonQuitter_2;
    QTableView *tableView;
    QLineEdit *le_input_research;
    QPushButton *le_research_btn;
    QPushButton *le_supprimer_btn;
    QPushButton *le_modifier_btn;
    QComboBox *le_comboBox;
    QPushButton *le_modifier_btn_2;
    QWidget *Supprimer;
    QPushButton *le_modifier_btn_confirm;
    QLabel *Prenom_5;
    QLabel *Prenom_2;
    QLabel *Date_2;
    QLineEdit *le_montant_modifier;
    QLabel *CIN_2;
    QLabel *Prenom_3;
    QLineEdit *le_id_modifier;
    QDateEdit *le_date_modifier;
    QComboBox *le_livreur_modifier;
    QWidget *tab;
    QWidget *widget_mont;
    QWidget *tab_2;
    QTableView *tableView_historique;
    QLabel *label_4;
    QMenuBar *menubar;
    QStatusBar *statusbar;

    void setupUi(QMainWindow *CommandeWindow)
    {
        if (CommandeWindow->objectName().isEmpty())
            CommandeWindow->setObjectName(QString::fromUtf8("CommandeWindow"));
        CommandeWindow->resize(1276, 738);
        centralwidget = new QWidget(CommandeWindow);
        centralwidget->setObjectName(QString::fromUtf8("centralwidget"));
        label = new QLabel(centralwidget);
        label->setObjectName(QString::fromUtf8("label"));
        label->setGeometry(QRect(40, 40, 141, 631));
        label->setAutoFillBackground(false);
        label->setStyleSheet(QString::fromUtf8("background-color: #FFFFFF;\n"
"color: rgb(170, 0, 0);\n"
"border-radius:20;"));
        label->setFrameShape(QFrame::Shape::Panel);
        label->setFrameShadow(QFrame::Shadow::Plain);
        Logo = new QLabel(centralwidget);
        Logo->setObjectName(QString::fromUtf8("Logo"));
        Logo->setGeometry(QRect(50, 50, 121, 121));
        Logo->setStyleSheet(QString::fromUtf8("#Logo{\n"
"\n"
"border-radius:16px;\n"
"\n"
"\n"
"background-color: #FFFFFF;\n"
"}\n"
"\n"
"#Logo:hover{\n"
"border-radius:20px;\n"
"font: 12pt 'Century Gothic';\n"
"background:#FFFFFF;\n"
"\n"
"\n"
"}"));
        Logo->setPixmap(QPixmap(QString::fromUtf8("../../Downloads/logosdf.png")));
        Logo->setScaledContents(true);
        Beneficier = new QPushButton(centralwidget);
        Beneficier->setObjectName(QString::fromUtf8("Beneficier"));
        Beneficier->setGeometry(QRect(60, 190, 101, 41));
        Beneficier->setStyleSheet(QString::fromUtf8("#Beneficier{\n"
"\n"
"border-radius:16px;\n"
"\n"
"\n"
"background-color: #4d95ee;\n"
"}\n"
"\n"
"#Beneficier:hover{\n"
"border-radius:20px;\n"
"font: 12pt 'Century Gothic';\n"
"background:#FFFFFF;\n"
"\n"
"\n"
"}"));
        Logout = new QPushButton(centralwidget);
        Logout->setObjectName(QString::fromUtf8("Logout"));
        Logout->setGeometry(QRect(50, 620, 111, 28));
        Logout->setStyleSheet(QString::fromUtf8("#Logout{\n"
"\n"
"border-radius:20px;\n"
"\n"
"\n"
"background-color: #4d95ee;\n"
"	background-color: rgb(60, 70, 225);\n"
"}\n"
"\n"
"#Logout:hover{\n"
"border-radius:20px;\n"
"background:#FFFFFF;\n"
"\n"
"\n"
"}"));
        Restauration = new QPushButton(centralwidget);
        Restauration->setObjectName(QString::fromUtf8("Restauration"));
        Restauration->setGeometry(QRect(60, 250, 101, 41));
        Restauration->setStyleSheet(QString::fromUtf8("#Restauration{\n"
"\n"
"border-radius:16px;\n"
"\n"
"\n"
"background-color: #4d95ee;\n"
"}\n"
"\n"
"#Restauration:hover{\n"
"border-radius:20px;\n"
"font: 8pt 'Century Gothic';\n"
"background:#FFFFFF;\n"
"\n"
"\n"
"}"));
        QTabBar = new QTabWidget(centralwidget);
        QTabBar->setObjectName(QString::fromUtf8("QTabBar"));
        QTabBar->setGeometry(QRect(190, 50, 1051, 611));
        QTabBar->setMinimumSize(QSize(0, 0));
        QFont font;
        font.setFamily(QString::fromUtf8("Microsoft YaHei UI Light"));
        font.setPointSize(16);
        font.setBold(false);
        font.setItalic(false);
        font.setKerning(true);
        QTabBar->setFont(font);
        QTabBar->setCursor(QCursor(Qt::PointingHandCursor));
        QTabBar->setAcceptDrops(false);
        QTabBar->setAutoFillBackground(false);
        QTabBar->setStyleSheet(QString::fromUtf8("\n"
"QTabBar::tab {\n"
"border-radius:16;\n"
"width:150px;\n"
"background: #4d95ee;\n"
"border: 20px  #535353;\n"
"border-bottom-color: #535353; \n"
"border-top-left-radius: 7px;\n"
"border-top-right-radius: 7px;\n"
"min-width: 90px;\n"
"padding: 12px;\n"
"color: rgb(172, 160, 190);\n"
"	color: #FFFFFF;\n"
"font: 12pt 'Century Gothic';\n"
"font-size:14px;Century Gothic, Helvetica, sans-serif;\n"
"font-weight:200;\n"
"}\n"
"QTabBar::tab:selected,QTabBar::tab:hover {\n"
"	\n"
"	font: 10pt 'Century Gothic';\n"
"	color: #3c18c3;\n"
"	background-color: #FFFFFF;\n"
"\n"
"}\n"
"QTabBar::tab:selected {\n"
"font: 12pt 'Century Gothic';\n"
"border-color: #760404;\n"
"border-bottom-color: #760404; /* same as pane color */\n"
"font: 12pt 'Century Gothic';\n"
"color: #3c18c3;\n"
"font-size: 16px;\n"
"font-family:Century Gothic,Solid;\n"
"font-weight:500;\n"
"\n"
"}\n"
"QTabBar::tab:!selected {\n"
"margin-top: 5px; /* make non-selected tabs look smaller */\n"
"}"));
        QTabBar->setTabPosition(QTabWidget::TabPosition::North);
        QTabBar->setTabShape(QTabWidget::TabShape::Rounded);
        QTabBar->setIconSize(QSize(10, 10));
        QTabBar->setUsesScrollButtons(false);
        QTabBar->setDocumentMode(false);
        QTabBar->setTabsClosable(false);
        QTabBar->setMovable(false);
        QTabBar->setTabBarAutoHide(false);
        QTabBarPage1_2 = new QWidget();
        QTabBarPage1_2->setObjectName(QString::fromUtf8("QTabBarPage1_2"));
        CIN = new QLabel(QTabBarPage1_2);
        CIN->setObjectName(QString::fromUtf8("CIN"));
        CIN->setGeometry(QRect(380, 267, 121, 31));
        Prenom = new QLabel(QTabBarPage1_2);
        Prenom->setObjectName(QString::fromUtf8("Prenom"));
        Prenom->setGeometry(QRect(380, 184, 111, 31));
        Date = new QLabel(QTabBarPage1_2);
        Date->setObjectName(QString::fromUtf8("Date"));
        Date->setGeometry(QRect(381, 230, 101, 16));
        label_5 = new QLabel(QTabBarPage1_2);
        label_5->setObjectName(QString::fromUtf8("label_5"));
        label_5->setGeometry(QRect(510, 100, 271, 331));
        label_5->setPixmap(QPixmap(QString::fromUtf8("../../Downloads/donation.png")));
        label_5->setScaledContents(true);
        CIN_3 = new QLabel(QTabBarPage1_2);
        CIN_3->setObjectName(QString::fromUtf8("CIN_3"));
        CIN_3->setGeometry(QRect(10, 370, 111, 31));
        le_montant = new QLineEdit(QTabBarPage1_2);
        le_montant->setObjectName(QString::fromUtf8("le_montant"));
        le_montant->setGeometry(QRect(540, 190, 113, 22));
        Ajouter = new QPushButton(QTabBarPage1_2);
        Ajouter->setObjectName(QString::fromUtf8("Ajouter"));
        Ajouter->setGeometry(QRect(450, 330, 131, 31));
        Prenom_4 = new QLabel(QTabBarPage1_2);
        Prenom_4->setObjectName(QString::fromUtf8("Prenom_4"));
        Prenom_4->setGeometry(QRect(380, 130, 111, 31));
        le_livreur = new QComboBox(QTabBarPage1_2);
        le_livreur->setObjectName(QString::fromUtf8("le_livreur"));
        le_livreur->setGeometry(QRect(540, 230, 111, 26));
        le_date = new QDateEdit(QTabBarPage1_2);
        le_date->setObjectName(QString::fromUtf8("le_date"));
        le_date->setGeometry(QRect(540, 270, 110, 26));
        QTabBar->addTab(QTabBarPage1_2, QString());
        Afficher = new QWidget();
        Afficher->setObjectName(QString::fromUtf8("Afficher"));
        BouttonQuitter_2 = new QPushButton(Afficher);
        BouttonQuitter_2->setObjectName(QString::fromUtf8("BouttonQuitter_2"));
        BouttonQuitter_2->setGeometry(QRect(1110, 470, 131, 31));
        tableView = new QTableView(Afficher);
        tableView->setObjectName(QString::fromUtf8("tableView"));
        tableView->setGeometry(QRect(70, 50, 911, 431));
        tableView->setSortingEnabled(true);
        tableView->verticalHeader()->setProperty("showSortIndicator", QVariant(false));
        le_input_research = new QLineEdit(Afficher);
        le_input_research->setObjectName(QString::fromUtf8("le_input_research"));
        le_input_research->setGeometry(QRect(720, 21, 141, 21));
        le_research_btn = new QPushButton(Afficher);
        le_research_btn->setObjectName(QString::fromUtf8("le_research_btn"));
        le_research_btn->setGeometry(QRect(870, 20, 93, 21));
        le_supprimer_btn = new QPushButton(Afficher);
        le_supprimer_btn->setObjectName(QString::fromUtf8("le_supprimer_btn"));
        le_supprimer_btn->setGeometry(QRect(890, 490, 93, 21));
        le_modifier_btn = new QPushButton(Afficher);
        le_modifier_btn->setObjectName(QString::fromUtf8("le_modifier_btn"));
        le_modifier_btn->setGeometry(QRect(780, 490, 93, 21));
        le_comboBox = new QComboBox(Afficher);
        le_comboBox->addItem(QString());
        le_comboBox->addItem(QString());
        le_comboBox->setObjectName(QString::fromUtf8("le_comboBox"));
        le_comboBox->setGeometry(QRect(622, 20, 81, 22));
        le_modifier_btn_2 = new QPushButton(Afficher);
        le_modifier_btn_2->setObjectName(QString::fromUtf8("le_modifier_btn_2"));
        le_modifier_btn_2->setGeometry(QRect(670, 490, 93, 21));
        QTabBar->addTab(Afficher, QString());
        Supprimer = new QWidget();
        Supprimer->setObjectName(QString::fromUtf8("Supprimer"));
        le_modifier_btn_confirm = new QPushButton(Supprimer);
        le_modifier_btn_confirm->setObjectName(QString::fromUtf8("le_modifier_btn_confirm"));
        le_modifier_btn_confirm->setGeometry(QRect(510, 306, 131, 31));
        Prenom_5 = new QLabel(Supprimer);
        Prenom_5->setObjectName(QString::fromUtf8("Prenom_5"));
        Prenom_5->setGeometry(QRect(400, 60, 111, 31));
        Prenom_2 = new QLabel(Supprimer);
        Prenom_2->setObjectName(QString::fromUtf8("Prenom_2"));
        Prenom_2->setGeometry(QRect(400, 154, 111, 31));
        Date_2 = new QLabel(Supprimer);
        Date_2->setObjectName(QString::fromUtf8("Date_2"));
        Date_2->setGeometry(QRect(401, 200, 101, 16));
        le_montant_modifier = new QLineEdit(Supprimer);
        le_montant_modifier->setObjectName(QString::fromUtf8("le_montant_modifier"));
        le_montant_modifier->setGeometry(QRect(560, 160, 113, 22));
        CIN_2 = new QLabel(Supprimer);
        CIN_2->setObjectName(QString::fromUtf8("CIN_2"));
        CIN_2->setGeometry(QRect(400, 237, 121, 31));
        Prenom_3 = new QLabel(Supprimer);
        Prenom_3->setObjectName(QString::fromUtf8("Prenom_3"));
        Prenom_3->setGeometry(QRect(400, 114, 111, 31));
        le_id_modifier = new QLineEdit(Supprimer);
        le_id_modifier->setObjectName(QString::fromUtf8("le_id_modifier"));
        le_id_modifier->setGeometry(QRect(560, 120, 113, 22));
        le_date_modifier = new QDateEdit(Supprimer);
        le_date_modifier->setObjectName(QString::fromUtf8("le_date_modifier"));
        le_date_modifier->setGeometry(QRect(560, 240, 110, 26));
        le_livreur_modifier = new QComboBox(Supprimer);
        le_livreur_modifier->setObjectName(QString::fromUtf8("le_livreur_modifier"));
        le_livreur_modifier->setGeometry(QRect(560, 200, 111, 26));
        QTabBar->addTab(Supprimer, QString());
        tab = new QWidget();
        tab->setObjectName(QString::fromUtf8("tab"));
        widget_mont = new QWidget(tab);
        widget_mont->setObjectName(QString::fromUtf8("widget_mont"));
        widget_mont->setGeometry(QRect(10, 10, 1021, 521));
        QTabBar->addTab(tab, QString());
        tab_2 = new QWidget();
        tab_2->setObjectName(QString::fromUtf8("tab_2"));
        tableView_historique = new QTableView(tab_2);
        tableView_historique->setObjectName(QString::fromUtf8("tableView_historique"));
        tableView_historique->setGeometry(QRect(10, 10, 1021, 481));
        QTabBar->addTab(tab_2, QString());
        label_4 = new QLabel(centralwidget);
        label_4->setObjectName(QString::fromUtf8("label_4"));
        label_4->setGeometry(QRect(30, 30, 1231, 671));
        label_4->setStyleSheet(QString::fromUtf8("background-color: #4d95ee;"));
        label_4->setPixmap(QPixmap(QString::fromUtf8("../../Downloads/fond-bleu-degrade-luxe-abstrait-bleu-fonce-lisse-vignette-noire-studio-banner.jpg")));
        CommandeWindow->setCentralWidget(centralwidget);
        label_4->raise();
        label->raise();
        Logo->raise();
        Beneficier->raise();
        Logout->raise();
        Restauration->raise();
        QTabBar->raise();
        menubar = new QMenuBar(CommandeWindow);
        menubar->setObjectName(QString::fromUtf8("menubar"));
        menubar->setGeometry(QRect(0, 0, 1276, 26));
        CommandeWindow->setMenuBar(menubar);
        statusbar = new QStatusBar(CommandeWindow);
        statusbar->setObjectName(QString::fromUtf8("statusbar"));
        CommandeWindow->setStatusBar(statusbar);

        retranslateUi(CommandeWindow);

        QTabBar->setCurrentIndex(3);


        QMetaObject::connectSlotsByName(CommandeWindow);
    } // setupUi

    void retranslateUi(QMainWindow *CommandeWindow)
    {
        CommandeWindow->setWindowTitle(QCoreApplication::translate("CommandeWindow", "MainWindow", nullptr));
        label->setText(QString());
        Logo->setText(QString());
        Beneficier->setText(QCoreApplication::translate("CommandeWindow", "Livreur", nullptr));
        Logout->setText(QCoreApplication::translate("CommandeWindow", "Logout", nullptr));
        Restauration->setText(QCoreApplication::translate("CommandeWindow", "Commande", nullptr));
        CIN->setText(QCoreApplication::translate("CommandeWindow", "Date du livraison", nullptr));
        Prenom->setText(QCoreApplication::translate("CommandeWindow", "Montant", nullptr));
        Date->setText(QCoreApplication::translate("CommandeWindow", "Livreur", nullptr));
        label_5->setText(QString());
        CIN_3->setText(QString());
        Ajouter->setText(QCoreApplication::translate("CommandeWindow", "Ajouter", nullptr));
        Prenom_4->setText(QCoreApplication::translate("CommandeWindow", "Commande", nullptr));
        QTabBar->setTabText(QTabBar->indexOf(QTabBarPage1_2), QCoreApplication::translate("CommandeWindow", "Ajouter", nullptr));
        BouttonQuitter_2->setText(QCoreApplication::translate("CommandeWindow", "Quitter", nullptr));
        le_research_btn->setText(QCoreApplication::translate("CommandeWindow", "Researcher", nullptr));
        le_supprimer_btn->setText(QCoreApplication::translate("CommandeWindow", "Supprimer", nullptr));
        le_modifier_btn->setText(QCoreApplication::translate("CommandeWindow", "Modifier", nullptr));
        le_comboBox->setItemText(0, QCoreApplication::translate("CommandeWindow", "Statut", nullptr));
        le_comboBox->setItemText(1, QCoreApplication::translate("CommandeWindow", "Montant", nullptr));

        le_modifier_btn_2->setText(QCoreApplication::translate("CommandeWindow", "Pdf", nullptr));
        QTabBar->setTabText(QTabBar->indexOf(Afficher), QCoreApplication::translate("CommandeWindow", "Afficher", nullptr));
        le_modifier_btn_confirm->setText(QCoreApplication::translate("CommandeWindow", "Modifier", nullptr));
        Prenom_5->setText(QCoreApplication::translate("CommandeWindow", "Commande", nullptr));
        Prenom_2->setText(QCoreApplication::translate("CommandeWindow", "Montant", nullptr));
        Date_2->setText(QCoreApplication::translate("CommandeWindow", "Livreur", nullptr));
        CIN_2->setText(QCoreApplication::translate("CommandeWindow", "Date du livraison", nullptr));
        Prenom_3->setText(QCoreApplication::translate("CommandeWindow", "ID", nullptr));
        QTabBar->setTabText(QTabBar->indexOf(Supprimer), QCoreApplication::translate("CommandeWindow", "Modifier", nullptr));
        QTabBar->setTabText(QTabBar->indexOf(tab), QCoreApplication::translate("CommandeWindow", "Stastique", nullptr));
        QTabBar->setTabText(QTabBar->indexOf(tab_2), QCoreApplication::translate("CommandeWindow", "Historique", nullptr));
        label_4->setText(QString());
    } // retranslateUi

};

namespace Ui {
    class CommandeWindow: public Ui_CommandeWindow {};
} // namespace Ui

QT_END_NAMESPACE

#endif // UI_COMMANDEWINDOW_H
