#ifndef ADDAPPOINTMENTDIALOG_H
#define ADDAPPOINTMENTDIALOG_H

#include <QDialog>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QString>
#include <QWidget>
#include <QWidget>
#include <QLabel>
#include "core/SpaSystem.h"

class AddAppointmentDialog : public QDialog {
    Q_OBJECT

private:
    SpaSystem* spa_system;

    QComboBox* combo_clients;
    QPushButton* btn_add_client;
    QComboBox* combo_services;
    QComboBox* combo_employees;
    QComboBox* combo_rooms;
    QDateTimeEdit* edit_datetime;
    QLabel* lbl_status_banner;
    QPushButton* btn_save;
    QPushButton* btn_cancel;

    void setup_ui();
    void populate_services();
    void populate_clients();
    void update_filtered_resources();
    void check_live_availability();

public:
    explicit AddAppointmentDialog(SpaSystem* system, QWidget* parent = nullptr);
    ~AddAppointmentDialog() override = default;

private slots:
    void on_service_changed(int index);
    void on_input_changed();
    void on_btn_add_client_clicked();
    void on_btn_save_clicked();
};

#endif //ADDAPPOINTMENTDIALOG_H