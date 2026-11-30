#ifndef ADDAPPOINTMENTDIALOG_H
#define ADDAPPOINTMENTDIALOG_H

#include <QObject>
#include <QMetaObject>
#include <QDialog>
#include <QComboBox>
#include <QDateTimeEdit>
#include <QPushButton>
#include <QString>
#include <QWidget>
#include <QLabel>
#include "core/SpaSystem.h"

class AddAppointmentDialog : public QDialog {
    Q_OBJECT

private:
    SpaSystem* spa_system;
    int fixed_employee_id; // ID зафиксированного мастера (-1 если открыто общей кнопкой)
    QString fixed_time_slot;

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
    void populate_services_for_fixed_employee();
    void populate_clients();
    void update_filtered_resources();
    void check_live_availability();

public:
    // 1. Для общей кнопки "+ Записать клиента" (свободный выбор мастера)
    explicit AddAppointmentDialog(SpaSystem* system, QWidget* parent = nullptr);

    // 2. Для клика по ячейке Google Календаря (мастер зафиксирован!)
    AddAppointmentDialog(SpaSystem* system, int preselected_emp_id,
                         const QString& preselected_time, QWidget* parent = nullptr);

    ~AddAppointmentDialog() = default;

private slots:
    void on_service_changed(int index);
    void on_input_changed();
    void on_btn_add_client_clicked();
    void on_btn_save_clicked();
};

#endif //ADDAPPOINTMENTDIALOG_H