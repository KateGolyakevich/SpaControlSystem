#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTableWidget>
#include <QTabWidget>
#include <QPushButton>
#include <QString>
#include <QTableWidgetItem>
#include <QBrush>
#include <QColor>
#include <QFont>
#include <QHeaderView>
#include <QMessageBox>
#include <QLabel>
#include "core/SpaSystem.h"

struct UserRoleSession {
    bool is_admin;
    int current_employee_id;
    std::string display_name;
};

class MainWindow : public QMainWindow {
    Q_OBJECT

private:
    SpaSystem spa_system;
    UserRoleSession user_session;

    // Виджеты интерфейса
    QLabel* lbl_user_info;
    QPushButton* btn_switch_user;

    QPushButton* btn_add_app;
    QPushButton* btn_complete_app;
    QPushButton* btn_create_pkg;
    QPushButton* btn_export_receipt;
    QPushButton* btn_refresh;

    QTabWidget* tab_widget;
    QTableWidget* table_calendar; // ТРЕБОВАНИЕ 1: Google Calendar сетка
    QTableWidget* table_appointments;
    QTableWidget* table_clients;
    QTableWidget* table_employees;
    QTableWidget* table_rooms;
    QTableWidget* table_services;
    QTableWidget* table_inventory;

    void setup_ui();
    void apply_role_permissions();
    void refresh_all_views();
    void refresh_calendar_grid();
    void refresh_appointments_table();
    void refresh_clients_table();
    void refresh_employees_table();
    void refresh_rooms_table();
    void refresh_services_table();
    void refresh_inventory_table();

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override = default;

private slots:
    void on_btn_switch_user_clicked();
    void on_btn_add_appointment_clicked();
    void on_btn_complete_appointment_clicked();
    void on_btn_create_package_clicked();
    void on_btn_export_receipt_clicked();
    void on_btn_refresh_clicked();
    void on_calendar_cell_clicked(int row, int column);
};

#endif //MAINWINDOW_H