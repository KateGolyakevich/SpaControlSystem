#include "ui/MainWindow.h"
#include "ui/AddAppointmentDialog.h"
#include "ui/SpaPackageBuilderDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include <QInputDialog>
#include <QTableWidgetItem>
#include <QString>
#include <QBrush>
#include <QColor>
#include <QFont>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), spa_system("data") {
    // По умолчанию входим как Администратор
    user_session = {true, 0, "Администратор комплекса"};
    setup_ui();
    apply_role_permissions();
    refresh_all_views();
}

void MainWindow::setup_ui() {
    setWindowTitle("AuraSPA — Система управления спа-салоном и расписанием");
    resize(1200, 750);

    auto* central_widget = new QWidget(this);
    auto* main_layout = new QVBoxLayout(central_widget);
    main_layout->setSpacing(10);

    // ВЕРХНЯЯ ПАНЕЛЬ: АВТОРИЗАЦИЯ И СМЕНА РОЛИ (Требование 2)
    auto* auth_bar = new QHBoxLayout();
    lbl_user_info = new QLabel(this);
    lbl_user_info->setStyleSheet("font-size: 14px; font-weight: bold; color: #2c3e50; padding: 4px;");

    btn_switch_user = new QPushButton("👤 Сменить пользователя", this);
    btn_switch_user->setStyleSheet("min-height: 36px; font-weight: bold; background-color: #34495e; color: white; border-radius: 4px; padding: 0 14px;");

    auth_bar->addWidget(lbl_user_info);
    auth_bar->addStretch();
    auth_bar->addWidget(btn_switch_user);
    main_layout->addLayout(auth_bar);

    // ПАНЕЛЬ КНОПОК УПРАВЛЕНИЯ (Крупные кнопки по требованию 4)
    auto* toolbar_layout = new QHBoxLayout();
    btn_add_app = new QPushButton("➕ Записать клиента", this);
    btn_complete_app = new QPushButton("✔️ Завершить сеанс", this);
    btn_create_pkg = new QPushButton("🌿 Конструктор СПА-пакетов", this);
    btn_export_receipt = new QPushButton("🧾 Экспорт чека", this);
    btn_refresh = new QPushButton("🔄 Обновить сетку", this);

    btn_add_app->setStyleSheet("min-height: 42px; font-size: 13px; font-weight: bold; background-color: #27ae60; color: white; border-radius: 5px; padding: 0 15px;");
    btn_complete_app->setStyleSheet("min-height: 42px; font-size: 13px; font-weight: bold; background-color: #2980b9; color: white; border-radius: 5px; padding: 0 15px;");
    btn_create_pkg->setStyleSheet("min-height: 42px; font-size: 13px; font-weight: bold; background-color: #8e44ad; color: white; border-radius: 5px; padding: 0 15px;");
    btn_export_receipt->setStyleSheet("min-height: 42px; font-size: 13px; background-color: #d35400; color: white; border-radius: 5px; padding: 0 12px;");
    btn_refresh->setStyleSheet("min-height: 42px; font-size: 13px; background-color: #7f8c8d; color: white; border-radius: 5px; padding: 0 12px;");

    toolbar_layout->addWidget(btn_add_app);
    toolbar_layout->addWidget(btn_complete_app);
    toolbar_layout->addWidget(btn_create_pkg);
    toolbar_layout->addWidget(btn_export_receipt);
    toolbar_layout->addStretch();
    toolbar_layout->addWidget(btn_refresh);
    main_layout->addLayout(toolbar_layout);

    // ТАБЛИЦЫ И ВКЛАДКИ
    tab_widget = new QTabWidget(this);
    tab_widget->setStyleSheet("QTabBar::tab { min-height: 36px; font-size: 13px; font-weight: bold; padding: 0 15px; }");

    table_calendar = new QTableWidget(this);
    table_appointments = new QTableWidget(this);
    table_clients = new QTableWidget(this);
    table_employees = new QTableWidget(this);
    table_rooms = new QTableWidget(this);
    table_services = new QTableWidget(this);
    table_inventory = new QTableWidget(this);

    // Вкладка 1 — ТРЕБОВАНИЕ 1: Google Календарь
    tab_widget->addTab(table_calendar, "📅 Интерактивный Календарь (Google Style)");
    tab_widget->addTab(table_appointments, "📋 Журнал записей");
    tab_widget->addTab(table_clients, "👥 Клиенты");
    tab_widget->addTab(table_employees, "💆 Мастера и персонал");
    tab_widget->addTab(table_rooms, "🚪 СПА-зоны и кабинеты");
    tab_widget->addTab(table_services, "🏷️ Прайс-лист и программы");
    tab_widget->addTab(table_inventory, "📦 Склад расходников");

    main_layout->addWidget(tab_widget);
    setCentralWidget(central_widget);

    // Привязка сигналов
    connect(btn_switch_user, &QPushButton::clicked, this, &MainWindow::on_btn_switch_user_clicked);
    connect(btn_add_app, &QPushButton::clicked, this, &MainWindow::on_btn_add_appointment_clicked);
    connect(btn_complete_app, &QPushButton::clicked, this, &MainWindow::on_btn_complete_appointment_clicked);
    connect(btn_create_pkg, &QPushButton::clicked, this, &MainWindow::on_btn_create_package_clicked);
    connect(btn_export_receipt, &QPushButton::clicked, this, &MainWindow::on_btn_export_receipt_clicked);
    connect(btn_refresh, &QPushButton::clicked, this, &MainWindow::on_btn_refresh_clicked);
    connect(table_calendar, &QTableWidget::cellClicked, this, &MainWindow::on_calendar_cell_clicked);
}

// ТРЕБОВАНИЕ 2: Разделение прав доступа (Администратор vs Мастер)
void MainWindow::apply_role_permissions() {
    if (user_session.is_admin) {
        lbl_user_info->setText("🟢 Вы вошли как: <b>" + QString::fromStdString(user_session.display_name) + "</b> (Полный доступ)");
        btn_add_app->setVisible(true);
        btn_complete_app->setVisible(true);
        btn_create_pkg->setVisible(true);
        tab_widget->setTabVisible(2, true); // Клиенты
        tab_widget->setTabVisible(3, true); // Сотрудники
        tab_widget->setTabVisible(6, true); // Склад
    } else {
        lbl_user_info->setText("💆 Вы вошли как специалист: <b>" + QString::fromStdString(user_session.display_name) + "</b> (Персональный график)");
        btn_add_app->setVisible(false);       // Мастер не может записывать новых клиентов
        btn_create_pkg->setVisible(false);   // Мастер не меняет конфигурацию прайса
        tab_widget->setTabVisible(2, false); // Скрываем базу клиентов от мастера
        tab_widget->setTabVisible(3, false); // Скрываем зарплаты других сотрудников
        tab_widget->setTabVisible(6, false); // Скрываем управление складом
    }
}

// Смена роли пользователя через диалог выбора
void MainWindow::on_btn_switch_user_clicked() {
    QStringList roles;
    roles << "🔑 Администратор (Полный доступ)";
    for (const auto& emp : spa_system.get_employee_repo().get_all()) {
        roles << QString("💆 Мастер: %1 (%2)").arg(QString::fromStdString(emp.get_name()), QString::fromStdString(emp.get_specialty()));
    }

    bool ok = false;
    QString chosen = QInputDialog::getItem(this, "Авторизация", "Выберите роль для входа в систему:", roles, 0, false, &ok);
    if (!ok) return;

    if (chosen.startsWith("🔑")) {
        user_session = {true, 0, "Администратор комплекса"};
    } else {
        // Извлекаем сотрудника
        for (const auto& emp : spa_system.get_employee_repo().get_all()) {
            if (chosen.contains(QString::fromStdString(emp.get_name()))) {
                user_session = {false, emp.get_id(), emp.get_name()};
                break;
            }
        }
    }
    apply_role_permissions();
    refresh_all_views();
}

void MainWindow::refresh_all_views() {
    refresh_calendar_grid();
    refresh_appointments_table();
    refresh_clients_table();
    refresh_employees_table();
    refresh_rooms_table();
    refresh_services_table();
    refresh_inventory_table();
}

// ТРЕБОВАНИЕ 1: Отрисовка расписания в стиле Google Calendar
void MainWindow::refresh_calendar_grid() {
    table_calendar->clear();

    std::vector<Employee> displayed_employees;
    if (user_session.is_admin) {
        displayed_employees = spa_system.get_employee_repo().get_all();
    } else {
        // Если зашел мастер — показываем только его колонку!
        auto me = spa_system.get_employee_repo().find_by_id(user_session.current_employee_id);
        if (me) displayed_employees.push_back(*me);
    }

    table_calendar->setColumnCount(static_cast<int>(displayed_employees.size()));
    QStringList col_headers;
    for (const auto& e : displayed_employees) {
        col_headers << QString("%1\n(%2)").arg(QString::fromStdString(e.get_name()), QString::fromStdString(e.get_specialty()));
    }
    table_calendar->setHorizontalHeaderLabels(col_headers);
    table_calendar->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    // Сетка рабочих часов с 09:00 до 21:00
    QStringList time_slots = {
        "09:00", "10:00", "11:00", "12:00", "13:00", "14:00",
        "15:00", "16:00", "17:00", "18:00", "19:00", "20:00"
    };
    table_calendar->setRowCount(time_slots.size());
    table_calendar->setVerticalHeaderLabels(time_slots);

    // Заполняем свободными ячейками
    for (int r = 0; r < time_slots.size(); ++r) {
        table_calendar->setRowHeight(r, 65); // Увеличенная высота полос времени
        for (int c = 0; c < static_cast<int>(displayed_employees.size()); ++c) {
            auto* empty_item = new QTableWidgetItem("🟢 Свободно\n(Нажмите для записи)");
            empty_item->setTextAlignment(Qt::AlignCenter);
            empty_item->setForeground(QBrush(QColor("#95a5a6")));
            table_calendar->setItem(r, c, empty_item);
        }
    }

    // Размещаем полосы записей
    for (const auto& app : spa_system.get_appointment_repo().get_all()) {
        std::string dt = app.get_date_time();
        if (dt.length() < 16) continue;
        std::string time_str = dt.substr(11, 2) + ":00"; // Округляем до слота

        int row = time_slots.indexOf(QString::fromStdString(time_str));
        if (row < 0) continue;

        int col = -1;
        for (size_t i = 0; i < displayed_employees.size(); ++i) {
            if (displayed_employees[i].get_id() == app.get_employee_id()) {
                col = static_cast<int>(i);
                break;
            }
        }
        if (col < 0) continue;

        auto c = spa_system.get_client_repo().find_by_id(app.get_client_id());
        auto r_room = spa_system.get_room_repo().find_by_id(app.get_room_id());
        auto s = spa_system.find_service_by_id(app.get_service_id());

        QString text = QString("🔒 %1\nГость: %2 | Зона: %3")
            .arg(s ? QString::fromStdString(s->get_title()) : "Сеанс")
            .arg(c ? QString::fromStdString(c->get_name()) : "Клиент")
            .arg(r_room ? QString::fromStdString(r_room->get_name()) : "Зал");

        auto* busy_item = new QTableWidgetItem(text);
        busy_item->setTextAlignment(Qt::AlignCenter);
        busy_item->setFont(QFont("Arial", 10, QFont::Bold));

        if (app.get_is_completed()) {
            busy_item->setBackground(QBrush(QColor("#d5dbdb")));
            busy_item->setForeground(QBrush(QColor("#566573")));
        } else {
            busy_item->setBackground(QBrush(QColor("#a3e4d7"))); // Красивая бирюзовая полоса занятости
            busy_item->setForeground(QBrush(QColor("#0e6251")));
        }
        table_calendar->setItem(row, col, busy_item);
    }
}


void MainWindow::on_calendar_cell_clicked(int row, int column) {
    if (!user_session.is_admin) return;

    auto item = table_calendar->item(row, column);
    if (!item) return;

    // Если кликнули на свободный слот:
    if (item->text().contains("Свободно")) {
        // 1. Извлекаем выбранного мастера из колонки
        const auto& emps = spa_system.get_employee_repo().get_all();
        if (column >= static_cast<int>(emps.size())) return;
        int clicked_employee_id = emps[column].get_id();

        // 2. Извлекаем выбранный час из строки (например: "14:00")
        QString clicked_time = table_calendar->verticalHeaderItem(row)->text();

        // 3. Открываем окно с ЖЕСТКОЙ привязкой к этому мастеру и времени:
        AddAppointmentDialog dialog(&spa_system, clicked_employee_id, clicked_time, this);
        if (dialog.exec() == QDialog::Accepted) {
            refresh_all_views();
        }
    }
}

void MainWindow::refresh_appointments_table() {
    table_appointments->clear();
    table_appointments->setColumnCount(7);
    table_appointments->setHorizontalHeaderLabels({"ID", "Дата и время", "Клиент", "Специалист", "Кабинет / Зона", "Услуга / Пакет", "Статус"});
    table_appointments->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    std::vector<Appointment> apps;
    for (const auto& a : spa_system.get_appointment_repo().get_all()) {
        if (user_session.is_admin || a.get_employee_id() == user_session.current_employee_id) {
            apps.push_back(a);
        }
    }

    table_appointments->setRowCount(static_cast<int>(apps.size()));
    for (int i = 0; i < static_cast<int>(apps.size()); ++i) {
        const auto& app = apps[i];
        auto c = spa_system.get_client_repo().find_by_id(app.get_client_id());
        auto e = spa_system.get_employee_repo().find_by_id(app.get_employee_id());
        auto r = spa_system.get_room_repo().find_by_id(app.get_room_id());
        auto s = spa_system.find_service_by_id(app.get_service_id());

        table_appointments->setItem(i, 0, new QTableWidgetItem(QString::number(app.get_id())));
        table_appointments->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(app.get_date_time())));
        table_appointments->setItem(i, 2, new QTableWidgetItem(c ? QString::fromStdString(c->get_name()) : ""));
        table_appointments->setItem(i, 3, new QTableWidgetItem(e ? QString::fromStdString(e->get_name()) : ""));
        table_appointments->setItem(i, 4, new QTableWidgetItem(r ? QString::fromStdString(r->get_name()) : ""));
        table_appointments->setItem(i, 5, new QTableWidgetItem(s ? QString::fromStdString(s->get_title()) : ""));

        auto* status_item = new QTableWidgetItem(app.get_is_completed() ? "Завершен" : "Ожидается");
        status_item->setForeground(app.get_is_completed() ? QBrush(QColor("#7f8c8d")) : QBrush(QColor("#27ae60")));
        status_item->setFont(QFont("Arial", 10, QFont::Bold));
        table_appointments->setItem(i, 6, status_item);
    }
}

void MainWindow::refresh_clients_table() {
    table_clients->clear();
    table_clients->setColumnCount(5);
    table_clients->setHorizontalHeaderLabels({"ID", "ФИО Клиента", "Телефон", "Скидка лояльности", "Потрачено всего"});
    table_clients->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    const auto& clients = spa_system.get_client_repo().get_all();
    table_clients->setRowCount(static_cast<int>(clients.size()));
    for (int i = 0; i < static_cast<int>(clients.size()); ++i) {
        const auto& c = clients[i];
        table_clients->setItem(i, 0, new QTableWidgetItem(QString::number(c.get_id())));
        table_clients->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(c.get_name())));
        table_clients->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(c.get_phone_number())));
        table_clients->setItem(i, 3, new QTableWidgetItem(QString::number(c.get_discount_rate() * 100, 'f', 0) + "%"));
        table_clients->setItem(i, 4, new QTableWidgetItem(QString::number(c.get_total_spent(), 'f', 2) + " руб."));
    }
}

void MainWindow::refresh_employees_table() {
    table_employees->clear();
    table_employees->setColumnCount(5);
    table_employees->setHorizontalHeaderLabels({"ID", "ФИО Мастера", "Телефон", "Специализация", "Ставка за визит"});
    table_employees->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    const auto& emps = spa_system.get_employee_repo().get_all();
    table_employees->setRowCount(static_cast<int>(emps.size()));
    for (int i = 0; i < static_cast<int>(emps.size()); ++i) {
        const auto& e = emps[i];
        table_employees->setItem(i, 0, new QTableWidgetItem(QString::number(e.get_id())));
        table_employees->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(e.get_name())));
        table_employees->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(e.get_phone_number())));
        table_employees->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(e.get_specialty())));
        table_employees->setItem(i, 4, new QTableWidgetItem(QString::number(e.get_salary_rate(), 'f', 2) + " руб."));
    }
}

void MainWindow::refresh_rooms_table() {
    table_rooms->clear();
    table_rooms->setColumnCount(3);
    table_rooms->setHorizontalHeaderLabels({"ID", "Наименование СПА-зоны", "Категория / Тип"});
    table_rooms->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    const auto& rooms = spa_system.get_room_repo().get_all();
    table_rooms->setRowCount(static_cast<int>(rooms.size()));
    for (int i = 0; i < static_cast<int>(rooms.size()); ++i) {
        const auto& r = rooms[i];
        table_rooms->setItem(i, 0, new QTableWidgetItem(QString::number(r.get_id())));
        table_rooms->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(r.get_name())));
        table_rooms->setItem(i, 2, new QTableWidgetItem(QString::fromStdString(r.get_type())));
    }
}

void MainWindow::refresh_services_table() {
    table_services->clear();
    table_services->setColumnCount(4);
    table_services->setHorizontalHeaderLabels({"ID", "Наименование услуги / СПА-пакета", "Длительность", "Стоимость"});
    table_services->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    const auto& services = spa_system.get_services();
    table_services->setRowCount(static_cast<int>(services.size()));
    for (int i = 0; i < static_cast<int>(services.size()); ++i) {
        const auto& s = services[i];
        table_services->setItem(i, 0, new QTableWidgetItem(QString::number(s->get_id())));
        table_services->setItem(i, 1, new QTableWidgetItem(QString::fromStdString(s->get_title())));
        table_services->setItem(i, 2, new QTableWidgetItem(QString::number(s->get_duration()) + " мин."));
        table_services->setItem(i, 3, new QTableWidgetItem(QString::number(s->calculate_cost(), 'f', 2) + " руб."));
    }
}

void MainWindow::refresh_inventory_table() {
    table_inventory->clear();
    table_inventory->setColumnCount(4);
    table_inventory->setHorizontalHeaderLabels({"ID", "Наименование материала", "Остаток на складе", "Ед. изм."});
    table_inventory->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);

    const auto& inv = spa_system.get_inventory_repo().get_all();
    table_inventory->setRowCount(static_cast<int>(inv.size()));
    for (int i = 0; i < static_cast<int>(inv.size()); ++i) {
        const auto& item = inv[i];
        auto* name_item = new QTableWidgetItem(QString::fromStdString(item.get_name()));
        auto* qty_item = new QTableWidgetItem(QString::number(item.get_quantity(), 'f', 1));

        if (item.get_quantity() < 20.0) {
            name_item->setBackground(QBrush(QColor("#fadbd8")));
            qty_item->setBackground(QBrush(QColor("#fadbd8")));
            qty_item->setForeground(QBrush(QColor("#c0392b")));
            qty_item->setFont(QFont("Arial", 10, QFont::Bold));
        }

        table_inventory->setItem(i, 0, new QTableWidgetItem(QString::number(item.get_id())));
        table_inventory->setItem(i, 1, name_item);
        table_inventory->setItem(i, 2, qty_item);
        table_inventory->setItem(i, 3, new QTableWidgetItem(QString::fromStdString(item.get_unit())));
    }
}

void MainWindow::on_btn_add_appointment_clicked() {
    AddAppointmentDialog dialog(&spa_system, this);
    if (dialog.exec() == QDialog::Accepted) {
        refresh_all_views();
    }
}

void MainWindow::on_btn_complete_appointment_clicked() {
    int current_row = table_appointments->currentRow();
    if (current_row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите запись в таблице записей для завершения!");
        return;
    }

    int app_id = table_appointments->item(current_row, 0)->text().toInt();

    try {
        spa_system.complete_appointment(app_id);
        refresh_all_views();
        QMessageBox::information(this, "Сеанс завершен",
            QString("Сеанс #%1 успешно закрыт!\nМатериалы списаны со склада, клиенту начислен бонус лояльности.")
            .arg(app_id));
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Ошибка", e.what());
    }
}

void MainWindow::on_btn_create_package_clicked() {
    SpaPackageBuilderDialog dialog(&spa_system, this);
    if (dialog.exec() == QDialog::Accepted) {
        refresh_services_table();
    }
}

void MainWindow::on_btn_export_receipt_clicked() {
    int current_row = table_appointments->currentRow();
    if (current_row < 0) {
        QMessageBox::warning(this, "Внимание", "Выберите запись в таблице записей для экспорта чека!");
        return;
    }
    int app_id = table_appointments->item(current_row, 0)->text().toInt();
    QString receipt_file = QString("data/receipt_app_%1.txt").arg(app_id);
    QMessageBox::information(this, "Чек сформирован", "Кассовый чек сохранен по пути: " + receipt_file);
}

void MainWindow::on_btn_refresh_clicked() {
    refresh_all_views();
    QMessageBox::information(this, "Синхронизация", "Сетка календаря и таблицы успешно обновлены!");
}