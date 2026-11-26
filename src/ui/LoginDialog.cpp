#include "ui/LoginDialog.h"
#include <QVBoxLayout>
#include <QLabel>
#include <QMessageBox>

LoginDialog::LoginDialog(SpaSystem* system, QWidget* parent)
    : QDialog(parent), spa_system(system) {
    session = {true, 0, "Администратор"};
    setup_ui();
}

void LoginDialog::setup_ui() {
    setWindowTitle("AuraSPA — Авторизация в системе");
    setFixedSize(400, 240);

    auto* layout = new QVBoxLayout(this);
    layout->setSpacing(15);

    auto* lbl_title = new QLabel("Вход в систему управления СПА", this);
    lbl_title->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50; text-align: center;");
    layout->addWidget(lbl_title);

    auto* lbl_hint = new QLabel("Выберите вашу роль или учетную запись мастера:", this);
    layout->addWidget(lbl_hint);

    combo_users = new QComboBox(this);
    combo_users->setStyleSheet("min-height: 38px; font-size: 14px;");
    combo_users->addItem("🔑 Администратор (Полный доступ)", -1);

    for (const auto& emp : spa_system->get_employee_repo().get_all()) {
        QString text = QString("💆 Мастер: %1 (%2)").arg(QString::fromStdString(emp.get_name()), QString::fromStdString(emp.get_specialty()));
        combo_users->addItem(text, emp.get_id());
    }
    layout->addWidget(combo_users);

    auto* btn_login = new QPushButton("Войти в систему", this);
    btn_login->setStyleSheet("min-height: 42px; font-size: 15px; font-weight: bold; background-color: #27ae60; color: white; border-radius: 5px;");
    layout->addWidget(btn_login);

    connect(btn_login, &QPushButton::clicked, this, &LoginDialog::on_btn_login_clicked);
}

void LoginDialog::on_btn_login_clicked() {
    int id = combo_users->currentData().toInt();
    if (id == -1) {
        session.is_admin = true;
        session.employee_id = 0;
        session.user_name = "Администратор";
    } else {
        auto emp = spa_system->get_employee_repo().find_by_id(id);
        session.is_admin = false;
        session.employee_id = id;
        session.user_name = emp ? emp->get_name() : "Мастер";
    }
    accept();
}
