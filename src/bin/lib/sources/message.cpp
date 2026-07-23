#include "../headers/message.hpp"

message::message(std::string new_text, importance new_imp, std::string new_time)
    : text(new_text), imp(new_imp), time(new_time) {}

message::message(std::string new_text, importance new_imp)
    : text(new_text), imp(new_imp) {
  if (new_text.empty())
    throw std::invalid_argument(
        "Невозможно перезаписать message: строка пуста");

  setTime(std::chrono::system_clock::now());
}

message::message(const message& new_mes)
    : text(new_mes.getText()),
      imp(new_mes.getImp()),
      time(new_mes.getTimeString()) {}

void message::setValue(std::string new_text, importance new_imp) {
  if (new_text.empty())
    throw std::invalid_argument(
        "Невозможно перезаписать message: строка пуста");

  setText(new_text);
  setImp(new_imp);
  setTime(std::chrono::system_clock::now());
}

void message::setText(std::string new_text) {
  if (new_text.empty())
    throw std::invalid_argument("Невозможно перезаписать текст: строка пуста");

  text = new_text;
}

void message::setImp(importance new_imp) noexcept { imp = new_imp; }

void message::setTime(std::string new_time) {
  if (new_time.empty())
    throw std::invalid_argument("Невозможно перезаписать время: строка пуста");

  std::stringstream ss(new_time);
  std::tm local_time = {};
  ss >> std::get_time(&local_time, "%Y-%m-%d %H-%M-%S");

  if (ss.fail() || !ss.eof())
    throw std::invalid_argument(
        "Неверный формат времени. Ожидаемый формат: "
        "YYYY-MM-DD HH-MM-SS"
        " (Год-Месяц-День Час-Минута-Секунда))");

  time = new_time;
}

void message::setTime(tm* local_time) {
  if (!local_time)
    throw std::invalid_argument("Аргумент setTime не может быть nullptr");

  std::stringstream ss;
  ss << std::put_time(local_time, "%Y-%m-%d %H-%M-%S");
  time = ss.str();
}

void message::setTime(std::chrono::system_clock::time_point new_time) {
  using namespace std::chrono;
  time_t new_time_t =
      duration_cast<seconds>(new_time.time_since_epoch()).count();
  std::tm local_time = {};
  localtime_r(&new_time_t, &local_time);
  setTime(&local_time);
}

std::string message::getText() const noexcept { return text; }

importance message::getImp() const noexcept { return imp; }

std::string message::getTimeString() const noexcept { return time; }

tm message::getTimeTM() const noexcept {
  std::stringstream ss(time);
  tm local_time = {};
  ss >> std::get_time(&local_time, "%Y-%m-%d %H-%M-%S");

  return local_time;
}

std::chrono::system_clock::time_point message::getTimeChrono() const noexcept {
  tm local_time = getTimeTM();

  return std::chrono::system_clock::from_time_t(std::mktime(&local_time));
}

message& message::operator=(const message& new_mes) noexcept {
  if (this != &new_mes) {
    text = new_mes.getText();
    imp = new_mes.getImp();
    time = new_mes.getTimeString();
  }
  return *this;
}

bool message::operator==(const message& new_mes) const noexcept {
  bool res = false;
  if ((this == &new_mes) ||
      (this->text == new_mes.getText() && this->imp == new_mes.getImp() &&
       this->time == new_mes.getTimeString()))
    res = true;

  return res;
}
