#ifndef LOGINDIALOG_H
#define LOGINDIALOG_H

#include <QObject>
#include <QMetaObject>
#include <QDialog>
#include <QComboBox>
#include <QPushButton>
#include "core/SpaSystem.h"

struct UserSession {
    bool is_admin;
    int employee_id;
    std::string user_name;
};

class LoginDialog : public QDialog {
    Q_OBJECT

private:
    SpaSystem* spa_system;
    QComboBox* combo_users;
    UserSession session;

    void setup_ui();

public:
    explicit LoginDialog(SpaSystem* system, QWidget* parent = nullptr);
    UserSession get_session() const { return session; }

private slots:
    void on_btn_login_clicked();
};

#endif //LOGINDIALOG_H
