#include "models/Service.h"
#include <iomanip>

Service::Service()
    : id(0), title(""), category("Общие процедуры"), price(0.0), duration_minutes(0) {}

Service::Service(int id, const std::string& title, double price, int duration_minutes, const std::string& cat)
    : id(id), title(title), price(price), duration_minutes(duration_minutes) {
    if (!cat.empty()) {
        category = cat;
    } else {
        if (title.find("массаж") != std::string::npos || title.find("Массаж") != std::string::npos) {
            category = "Массаж";
        } else if (title.find("парение") != std::string::npos || title.find("бочк") != std::string::npos ||
                   title.find("баня") != std::string::npos || title.find("Хаммам") != std::string::npos) {
            category = "Банные практики";
        } else if (title.find("скраб") != std::string::npos || title.find("Шоколад") != std::string::npos) {
            category = "Косметология";
        } else if (title.find("Бассейн") != std::string::npos || title.find("аква") != std::string::npos) {
            category = "Аква-зона";
        } else {
            category = "СПА-программа";
        }
    }
}

int Service::get_id() const {
    return id;
}

const std::string& Service::get_title() const {
    return title;
}

const std::string& Service::get_category() const {
    return category;
}

double Service::calculate_cost() const {
    return price;
}

int Service::get_duration() const {
    return duration_minutes;
}

void Service::set_title(const std::string& new_title) {
    title = new_title;
}

void Service::set_category(const std::string& new_category) {
    category = new_category;
}

void Service::set_price(double new_price) {
    price = new_price;
}

void Service::set_duration_minutes(int new_duration) {
    duration_minutes = new_duration;
}

std::ostream& operator<<(std::ostream& os, const Service& service) {
    os << "SERVICE;"
       << service.id << ";"
       << service.title << ";"
       << std::fixed << std::setprecision(2) << service.price << ";"
       << service.duration_minutes;
    return os;
}