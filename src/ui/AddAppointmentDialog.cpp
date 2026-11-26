#include "ui/AddAppointmentDialog.h"
#include "core/Exceptions.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>
#include <QInputDialog>
#include <QDateTime>

AddAppointmentDialog::AddAppointmentDialog(SpaSystem* system, QWidget* parent)
    : QDialog(parent), spa_system(system) {
    setup_ui();
    populate_services();
    populate_clients();
    update_filtered_resources();
    check_live_availability();
}

void AddAppointmentDialog::setup_ui() {
    setWindowTitle("Новая запись на сеанс (Планировщик AuraSPA)");
    setFixedSize(560, 480);

    auto* main_layout = new QVBoxLayout(this);
    main_layout->setSpacing(12);

    // Заголовок формы
    auto* lbl_title = new QLabel("Запись на СПА-процедуру", this);
    lbl_title->setStyleSheet("font-size: 16px; font-weight: bold; color: #2c3e50; margin-bottom: 5px;");
    main_layout->addWidget(lbl_title);

    auto* form_layout = new QFormLayout();
    form_layout->setSpacing(10);

    // 1. УСЛУГА (Сначала выбираем услугу, чтобы отфильтровать мастеров и залы!)
    combo_services = new QComboBox(this);
    combo_services->setStyleSheet("min-height: 38px; font-size: 13px;");
    form_layout->addRow("<b>1. Процедура / СПА-пакет:</b>", combo_services);

    // 2. КЛИЕНТ + Кнопка быстрого добавления [+ Новый]
    auto* client_layout = new QHBoxLayout();
    combo_clients = new QComboBox(this);
    combo_clients->setStyleSheet("min-height: 38px; font-size: 13px;");

    btn_add_client = new QPushButton("+ Новый", this);
    btn_add_client->setStyleSheet("min-height: 38px; font-weight: bold; background-color: #34495e; color: white; border-radius: 4px; padding: 0 12px;");

    client_layout->addWidget(combo_clients, 1);
    client_layout->addWidget(btn_add_client);
    form_layout->addRow("<b>2. Клиент салона:</b>", client_layout);

    // 3. МАСТЕР (Только подходящей квалификации!)
    combo_employees = new QComboBox(this);
    combo_employees->setStyleSheet("min-height: 38px; font-size: 13px;");
    form_layout->addRow("<b>3. Сертифицированный мастер:</b>", combo_employees);

    // 4. СПА-ЗОНА / КАБИНЕТ (Только подходящего типа!)
    combo_rooms = new QComboBox(this);
    combo_rooms->setStyleSheet("min-height: 38px; font-size: 13px;");
    form_layout->addRow("<b>4. Кабинет / Зона комплекса:</b>", combo_rooms);

    // 5. ДАТА И ВРЕМЯ (Увеличенное поле по требованию 4)
    edit_datetime = new QDateTimeEdit(QDateTime::currentDateTime(), this);
    edit_datetime->setDisplayFormat("yyyy-MM-dd   HH:mm");
    edit_datetime->setCalendarPopup(true);
    edit_datetime->setStyleSheet("min-height: 42px; font-size: 15px; font-weight: bold; padding-left: 8px;");
    form_layout->addRow("<b>5. Дата и время визита:</b>", edit_datetime);

    main_layout->addLayout(form_layout);

    lbl_status_banner = new QLabel(this);
    lbl_status_banner->setAlignment(Qt::AlignCenter);
    lbl_status_banner->setStyleSheet("min-height: 36px; font-size: 13px; font-weight: bold; border-radius: 4px; border: 1px solid #bdc3c7; background-color: #ecf0f1;");
    main_layout->addWidget(lbl_status_banner);

    auto* btn_layout = new QHBoxLayout();
    btn_save = new QPushButton("Подтвердить бронирование", this);
    btn_save->setStyleSheet("min-height: 44px; font-size: 14px; font-weight: bold; background-color: #27ae60; color: white; border-radius: 5px;");

    btn_cancel = new QPushButton("Отмена", this);
    btn_cancel->setStyleSheet("min-height: 44px; font-size: 14px; background-color: #95a5a6; color: white; border-radius: 5px;");

    btn_layout->addWidget(btn_cancel);
    btn_layout->addWidget(btn_save);
    main_layout->addLayout(btn_layout);

    // Сигналы и слоты
    connect(combo_services, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AddAppointmentDialog::on_service_changed);
    connect(combo_employees, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AddAppointmentDialog::on_input_changed);
    connect(combo_rooms, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &AddAppointmentDialog::on_input_changed);
    connect(edit_datetime, &QDateTimeEdit::dateTimeChanged, this, &AddAppointmentDialog::on_input_changed);
    connect(btn_add_client, &QPushButton::clicked, this, &AddAppointmentDialog::on_btn_add_client_clicked);
    connect(btn_save, &QPushButton::clicked, this, &AddAppointmentDialog::on_btn_save_clicked);
    connect(btn_cancel, &QPushButton::clicked, this, &QDialog::reject);
}

void AddAppointmentDialog::populate_services() {
    combo_services->clear();
    for (const auto& s : spa_system->get_services()) {
        QString text = QString("%1 (%2 мин, %3 руб.)")
            .arg(QString::fromStdString(s->get_title()))
            .arg(s->get_duration())
            .arg(static_cast<int>(s->calculate_cost()));
        combo_services->addItem(text, s->get_id());
    }
}

void AddAppointmentDialog::populate_clients() {
    combo_clients->clear();
    for (const auto& c : spa_system->get_client_repo().get_all()) {
        QString text = QString("%1 (%2) [Скидка: %3%]")
            .arg(QString::fromStdString(c.get_name()))
            .arg(QString::fromStdString(c.get_phone_number()))
            .arg(c.get_discount_rate() * 100, 0, 'f', 0);
        combo_clients->addItem(text, c.get_id());
    }
}

// ТРЕБОВАНИЕ 3: Фильтрация совместимости (никаких банщиков на массаже!)
void AddAppointmentDialog::update_filtered_resources() {
    if (combo_services->count() == 0) return;
    int service_id = combo_services->currentData().toInt();
    auto service = spa_system->find_service_by_id(service_id);
    if (!service) return;

    std::string title = service->get_title();

    // 1. Фильтруем мастеров по квалификации
    combo_employees->clear();
    for (const auto& emp : spa_system->get_employee_repo().get_all()) {
        std::string spec = emp.get_specialty();
        bool compatible = false;

        if (title.find("массаж") != std::string::npos && spec.find("Массажист") != std::string::npos) compatible = true;
        else if (title.find("парение") != std::string::npos && (spec.find("Пармейстер") != std::string::npos || spec.find("банных") != std::string::npos)) compatible = true;
        else if (title.find("бочк") != std::string::npos && (spec.find("Массажист") != std::string::npos || spec.find("банных") != std::string::npos)) compatible = true;
        else if (title.find("Хаммам") != std::string::npos && spec.find("банных") != std::string::npos) compatible = true;
        else if (title.find("Лимфодренаж") != std::string::npos && spec.find("Лимфодренаж") != std::string::npos) compatible = true;
        else if (title.find("СПА-программа") != std::string::npos) compatible = true; // Пакеты могут вести ведущие мастера

        if (compatible) {
            combo_employees->addItem(QString::fromStdString(emp.get_name() + " (" + spec + ")"), emp.get_id());
        }
    }

    // Если точных нет, покажем всех, чтобы список не был пуст
    if (combo_employees->count() == 0) {
        for (const auto& emp : spa_system->get_employee_repo().get_all()) {
            combo_employees->addItem(QString::fromStdString(emp.get_name() + " (" + emp.get_specialty() + ")"), emp.get_id());
        }
    }

    // 2. Фильтруем помещения под процедуру
    combo_rooms->clear();
    for (const auto& room : spa_system->get_room_repo().get_all()) {
        std::string r_name = room.get_name();
        bool match = false;

        if (title.find("баня") != std::string::npos || title.find("парение") != std::string::npos) match = (r_name.find("баня") != std::string::npos);
        else if (title.find("Хаммам") != std::string::npos) match = (r_name.find("Хаммам") != std::string::npos);
        else if (title.find("бочк") != std::string::npos) match = (r_name.find("бочк") != std::string::npos);
        else if (title.find("массаж") != std::string::npos) match = (r_name.find("Кабинет") != std::string::npos);
        else match = true;

        if (match) {
            combo_rooms->addItem(QString::fromStdString(room.get_name() + " [" + room.get_type() + "]"), room.get_id());
        }
    }
    if (combo_rooms->count() == 0) {
        for (const auto& r : spa_system->get_room_repo().get_all()) {
            combo_rooms->addItem(QString::fromStdString(r.get_name() + " [" + r.get_type() + "]"), r.get_id());
        }
    }
}

// ТРЕБОВАНИЕ 5: Превентивная проверка доступности (живой индикатор без всплывающих ошибок)
void AddAppointmentDialog::check_live_availability() {
    if (combo_employees->count() == 0 || combo_rooms->count() == 0 || combo_services->count() == 0) {
        lbl_status_banner->setText("⚠️ Не выбраны необходимые ресурсы");
        lbl_status_banner->setStyleSheet("background-color: #fcf3cf; color: #7d6608; font-weight: bold;");
        btn_save->setEnabled(false);
        return;
    }

    int employee_id = combo_employees->currentData().toInt();
    int room_id = combo_rooms->currentData().toInt();
    int service_id = combo_services->currentData().toInt();
    std::string dt_str = edit_datetime->dateTime().toString("yyyy-MM-dd HH:mm").toStdString();

    auto service = spa_system->find_service_by_id(service_id);
    int dur = service ? service->get_duration() : 60;

    bool is_busy = spa_system->check_collision(employee_id, room_id, dt_str, dur);

    if (is_busy) {
        lbl_status_banner->setText("🔴 ЗАНЯТО: Мастер или СПА-зона уже забронированы на это время!");
        lbl_status_banner->setStyleSheet("background-color: #fadbd8; color: #922b21; font-weight: bold;");
        btn_save->setEnabled(false); // Защита от дурака: кнопка отключается!
    } else {
        lbl_status_banner->setText("🟢 СВОБОДНО: Ресурсы и мастер доступны для записи");
        lbl_status_banner->setStyleSheet("background-color: #d4efdf; color: #196f3d; font-weight: bold;");
        btn_save->setEnabled(true);
    }
}

void AddAppointmentDialog::on_service_changed(int) {
    update_filtered_resources();
    check_live_availability();
}

void AddAppointmentDialog::on_input_changed() {
    check_live_availability();
}

// ТРЕБОВАНИЕ 6: Добавление нового клиента на лету
void AddAppointmentDialog::on_btn_add_client_clicked() {
    bool ok_name = false;
    QString name = QInputDialog::getText(this, "Новый клиент", "Введите ФИО клиента:", QLineEdit::Normal, "", &ok_name);
    if (!ok_name || name.trimmed().isEmpty()) return;

    bool ok_phone = false;
    QString phone = QInputDialog::getText(this, "Новый клиент", "Введите номер телефона:", QLineEdit::Normal, "+7", &ok_phone);
    if (!ok_phone || phone.trimmed().isEmpty()) return;

    // Генерируем новый ID и сохраняем клиента
    int max_id = 0;
    for (const auto& c : spa_system->get_client_repo().get_all()) {
        if (c.get_id() > max_id) max_id = c.get_id();
    }
    int new_id = max_id + 1;
    spa_system->get_client_repo().add(Client(new_id, name.toStdString(), phone.toStdString(), 0.0, 0.0));
    spa_system->save_all_data();

    // Обновляем список и сразу выбираем созданного клиента
    populate_clients();
    for (int i = 0; i < combo_clients->count(); ++i) {
        if (combo_clients->itemData(i).toInt() == new_id) {
            combo_clients->setCurrentIndex(i);
            break;
        }
    }
    QMessageBox::information(this, "Успех", "Новый клиент успешно добавлен и выбран для записи!");
}

void AddAppointmentDialog::on_btn_save_clicked() {
    int client_id = combo_clients->currentData().toInt();
    int employee_id = combo_employees->currentData().toInt();
    int room_id = combo_rooms->currentData().toInt();
    int service_id = combo_services->currentData().toInt();
    std::string dt_str = edit_datetime->dateTime().toString("yyyy-MM-dd HH:mm").toStdString();

    try {
        spa_system->schedule_appointment(client_id, employee_id, room_id, service_id, dt_str);
        QMessageBox::information(this, "Бронирование подтверждено", "Запись успешно сохранена в расписании салона!");
        accept();
    } catch (const ResourceCollisionException& e) {
        QMessageBox::critical(this, "Ошибка бронирования", e.what());
    }
}