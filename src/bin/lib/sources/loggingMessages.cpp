#include "../headers/loggingMessages.hpp"

// 1 Библиотека должна быть динамической.
// 2 Библиотека при инициализации должна принимать следующие параметры:
//    a. Имя файла журнала.
//    b. Уровень важности сообщения по умолчанию. Сообщения с уровнем ниже
//    заданного не должны записываться в
//   	 журнал. Уровень рекомендуется задавать с помощью перечисления с
//   понятными именами. Достаточно трех 	 уровней важности.
// 3 В журнале должны быть сохранена следующая информация:
//    a. Текст сообщения.
//    b. Уровень важности.
//    c. Время получения сообщения.
// 4 После инициализации должна быть возможность менять уровень важности
// сообщений по умолчанию.

loggingMessages::loggingMessages(const std::string& new_name,
                                 const importance& new_imp)
    : data(), name(new_name), default_imp(new_imp) {
  if (new_name.empty())
    throw std::invalid_argument(
        "Невозможно создать loggingMessages: строка пуста");
}

loggingMessages::loggingMessages(const loggingMessages& log)
    : name(log.get_name()), default_imp(log.get_default_imp()) {
  for (size_t i = 0; i < log.size(); ++i) {
    push_back_private(log[i]);
  }
}

void loggingMessages::set_name(const std::string& new_name) noexcept {
  name = new_name;
}

void loggingMessages::set_default_imp(const importance& new_imp) noexcept {
  default_imp = new_imp;
}

importance loggingMessages::get_default_imp() const noexcept {
  return default_imp;
}

std::string loggingMessages::get_name() const noexcept { return name; }

void loggingMessages::push_back_private(const std::string& new_text,
                                        std::optional<importance> new_imp) {
  if (new_text.empty())
    throw std::invalid_argument("Невозможно записать message: строка пуста");

  importance imp = new_imp.value_or(default_imp);

  if (imp >= default_imp) data.emplace_back(new_text, imp);
}

void loggingMessages::push_back_private(const message& new_mes) {
  if (new_mes.getImp() >= default_imp) data.push_back(new_mes);
}

void loggingMessages::push_back_private(message&& new_mes) {
  if (new_mes.getImp() >= default_imp) data.push_back(std::move(new_mes));
}

void loggingMessages::push_back(const std::string& new_text,
                                std::optional<importance> new_imp) {
  std::lock_guard<std::mutex> lock(mtx);

  push_back_private(new_text, new_imp);
}

void loggingMessages::push_back(const message& new_mes) {
  std::lock_guard<std::mutex> lock(mtx);

  push_back_private(new_mes);
}

void loggingMessages::push_back(message&& new_mes) {
  std::lock_guard<std::mutex> lock(mtx);

  push_back_private(std::move(new_mes));
}

void loggingMessages::erase(size_t index) {
  size_t getsize = size();
  std::lock_guard<std::mutex> lock(mtx);

  if (index >= getsize)
    throw std::out_of_range("Введённый иднекс выходит за пределы массива");

  data.erase(data.begin() + index);
}

std::size_t loggingMessages::size() const {
  std::lock_guard<std::mutex> lock(mtx);

  return data.size();
}

message& loggingMessages::operator[](size_t index) {
  std::lock_guard<std::mutex> lock(mtx);
  if (index >= data.size())
    throw std::out_of_range("Введённый иднекс выходит за пределы массива");

  return data[index];
}

const message& loggingMessages::operator[](size_t index) const {
  std::lock_guard<std::mutex> lock(mtx);

  if (index >= data.size())
    throw std::out_of_range("Введённый иднекс выходит за пределы массива");

  return data[index];
}

void loggingMessages::saveToFile() {
  std::lock_guard<std::mutex> lock(mtx);

  std::ofstream file(name + ".txt");
  if (!file.is_open())
    throw std::runtime_error("Не удалось открыть/создать файл");

  for (size_t i = 0; i < data.size(); ++i) {
    file << data[i].getText() << '\n';
    file << static_cast<int>(data[i].getImp()) << '\n';
    file << data[i].getTimeString() << '\n';
  }
  file.close();
}

void loggingMessages::loadFromFile() {
  std::lock_guard<std::mutex> lock(mtx);
  std::ifstream file(name + ".txt");

  if (!file.is_open()) throw std::runtime_error("Не удалось открыть файл");

  std::string text;
  std::string str_imp;
  std::string time;

  while (getline(file, text)) {
    if (getline(file, str_imp)) {
      if (getline(file, time)) {
        push_back_private(
            message(text, static_cast<importance>(std::stoi(str_imp)), time));
      } else {
        push_back_private(text, static_cast<importance>(std::stoi(str_imp)));
      }
    } else {
      push_back_private(text);
    }
  }

  file.close();
}
