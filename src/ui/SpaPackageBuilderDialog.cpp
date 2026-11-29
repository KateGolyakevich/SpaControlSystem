#include "ui/SpaPackageBuilderDialog.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QMessageBox>

SpaPackageBuilderDialog::SpaPackageBuilderDialog(SpaSystem* system, QWidget* parent)
    : QDialog(parent), spa_system(system) {
    setup_ui();
    populate_available_services();
    update_summary();
}

void SpaPackageBuilderDialog::setup_ui() {
    setWindowTitle("Конструктор комплексных СПА-программ");
    setFixedSize(700, 520);

    auto* main_layout = new QVBoxLayout(this);
    auto* form_layout = new QFormLayout();

    edit_title = new QLineEdit(this);
    edit_title->setPlaceholderText("Например: СПА-день \"Восточная перезагрузка\"");
    edit_title->setStyleSheet("min-height: 36px; font-size: 13px;");

    spin_discount = new QDoubleSpinBox(this);
    spin_discount->setRange(0.0, 50.0);
    spin_discount->setValue(15.0);
    spin_discount->setSuffix(" %");
    spin_discount->setStyleSheet("min-height: 36px; font-size: 13px;");

    combo_category_filter = new QComboBox(this);
    combo_category_filter->setStyleSheet("min-height: 36px; font-size: 13px;");
    combo_category_filter->addItem("📋 Все категории процедур", "Все");
    combo_category_filter->addItem("💆 Массажи", "Массаж");
    combo_category_filter->addItem("🔥 Банные практики и пар", "Банные практики");
    combo_category_filter->addItem("✨ Косметология и скрабы", "Косметология");
    combo_category_filter->addItem("🌊 Аква-зона и бассейн", "Аква-зона");

    form_layout->addRow("<b>Название новой программы:</b>", edit_title);
    form_layout->addRow("<b>Комплексная скидка:</b>", spin_discount);
    form_layout->addRow("<b>Фильтр каталога процедур:</b>", combo_category_filter);
    main_layout->addLayout(form_layout);

    auto* lists_layout = new QHBoxLayout();
    list_available = new QListWidget(this);
    list_selected = new QListWidget(this);

    auto* mid_btn_layout = new QVBoxLayout();
    auto* btn_add = new QPushButton(">>", this);
    auto* btn_remove = new QPushButton("<<", this);
    btn_add->setStyleSheet("min-height: 36px; font-weight: bold; font-size: 14px;");
    btn_remove->setStyleSheet("min-height: 36px; font-weight: bold; font-size: 14px;");
    mid_btn_layout->addStretch();
    mid_btn_layout->addWidget(btn_add);
    mid_btn_layout->addWidget(btn_remove);
    mid_btn_layout->addStretch();

    lists_layout->addWidget(list_available, 1);
    lists_layout->addLayout(mid_btn_layout);
    lists_layout->addWidget(list_selected, 1);
    main_layout->addLayout(lists_layout);

    label_summary = new QLabel(this);
    label_summary->setStyleSheet("font-weight: bold; color: #2c3e50; font-size: 13px; padding: 4px;");
    main_layout->addWidget(label_summary);

    label_resource_info = new QLabel(this);
    label_resource_info->setStyleSheet("color: #7f8c8d; font-size: 12px; padding: 2px;");
    main_layout->addWidget(label_resource_info);

    auto* bottom_layout = new QHBoxLayout();
    auto* btn_save = new QPushButton("Сохранить СПА-пакет в прайс", this);
    btn_save->setStyleSheet("min-height: 42px; font-size: 13px; font-weight: bold; background-color: #27ae60; color: white; border-radius: 5px;");

    auto* btn_close = new QPushButton("Закрыть", this);
    btn_close->setStyleSheet("min-height: 42px; font-size: 13px; background-color: #95a5a6; color: white; border-radius: 5px;");

    bottom_layout->addStretch();
    bottom_layout->addWidget(btn_close);
    bottom_layout->addWidget(btn_save);
    main_layout->addLayout(bottom_layout);

    connect(combo_category_filter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &SpaPackageBuilderDialog::on_filter_changed);
    connect(btn_add, &QPushButton::clicked, this, &SpaPackageBuilderDialog::on_btn_add_service_clicked);
    connect(btn_remove, &QPushButton::clicked, this, &SpaPackageBuilderDialog::on_btn_remove_service_clicked);
    connect(spin_discount, QOverload<double>::of(&QDoubleSpinBox::valueChanged), this, &SpaPackageBuilderDialog::update_summary);
    connect(btn_save, &QPushButton::clicked, this, &SpaPackageBuilderDialog::on_btn_save_package_clicked);
    connect(btn_close, &QPushButton::clicked, this, &QDialog::reject);
}

void SpaPackageBuilderDialog::populate_available_services() {
    list_available->clear();
    QString selected_cat = combo_category_filter->currentData().toString();

    for (const auto& s : spa_system->get_services()) {
        if (s->get_title().find("СПА-программа") != std::string::npos) continue;

        if (selected_cat != "Все" && QString::fromStdString(s->get_category()) != selected_cat) {
            continue;
        }

        auto item = new QListWidgetItem(QString("%1 [%2] (%3 мин, %4 руб.)")
            .arg(QString::fromStdString(s->get_title()))
            .arg(QString::fromStdString(s->get_category()))
            .arg(s->get_duration())
            .arg(static_cast<int>(s->calculate_cost())));
        item->setData(Qt::UserRole, s->get_id());
        list_available->addItem(item);
    }
}

void SpaPackageBuilderDialog::on_filter_changed(int) {
    populate_available_services();
}

void SpaPackageBuilderDialog::on_btn_add_service_clicked() {
    auto current_item = list_available->currentItem();
    if (!current_item) return;

    int service_id = current_item->data(Qt::UserRole).toInt();

    // Защита от дубликатов процедур
    for (int existing_id : selected_service_ids) {
        if (existing_id == service_id) {
            QMessageBox::warning(this, "Повтор услуги", "Данная процедура уже добавлена в состав этого пакета!");
            return;
        }
    }

    selected_service_ids.push_back(service_id);

    auto new_item = new QListWidgetItem(current_item->text());
    new_item->setData(Qt::UserRole, service_id);
    list_selected->addItem(new_item);

    update_summary();
}

void SpaPackageBuilderDialog::on_btn_remove_service_clicked() {
    int row = list_selected->currentRow();
    if (row < 0) return;

    selected_service_ids.erase(selected_service_ids.begin() + row);
    delete list_selected->takeItem(row);

    update_summary();
}

void SpaPackageBuilderDialog::update_summary() {
    double total_base = 0.0;
    int total_minutes = 0;
    QStringList required_zones;

    for (int id : selected_service_ids) {
        auto s = spa_system->find_service_by_id(id);
        if (s) {
            total_base += s->calculate_cost();
            total_minutes += s->get_duration();

            std::string cat = s->get_category();
            if (cat == "Банные практики" && !required_zones.contains("Термальная зона")) required_zones << "Термальная зона";
            if (cat == "Массаж" && !required_zones.contains("Массажный зал")) required_zones << "Массажный зал";
            if (cat == "Аква-зона" && !required_zones.contains("Аква-зона")) required_zones << "Аква-зона";
        }
    }

    double discount_rate = spin_discount->value() / 100.0;
    double final_cost = total_base * (1.0 - discount_rate);

    label_summary->setText(QString("Итого: Длительность: %1 мин. | Базовая: %2 руб. | Со скидкой: %3 руб.")
        .arg(total_minutes)
        .arg(total_base, 0, 'f', 2)
        .arg(final_cost, 0, 'f', 2));

    label_resource_info->setText("Необходимые зоны для проведения: " +
        (required_zones.isEmpty() ? "Не определены" : required_zones.join(", ")));
}

void SpaPackageBuilderDialog::on_btn_save_package_clicked() {
    QString title = edit_title->text().trimmed();
    if (title.isEmpty()) {
        QMessageBox::warning(this, "Внимание", "Введите наименование СПА-пакета!");
        return;
    }
    if (selected_service_ids.empty()) {
        QMessageBox::warning(this, "Внимание", "Добавьте хотя бы одну процедуру в пакет!");
        return;
    }

    for (const auto& s : spa_system->get_services()) {
        if (s->get_title() == title.toStdString()) {
            QMessageBox::warning(this, "Дубликат", "Услуга или программа с таким названием уже существует!");
            return;
        }
    }

    double discount = spin_discount->value() / 100.0;
    spa_system->create_spa_package(title.toStdString(), discount, selected_service_ids);

    QMessageBox::information(this, "Успех", "СПА-пакет успешно зарегистрирован и доступен для записи!");
    accept();
}