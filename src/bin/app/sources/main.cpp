#include "../headers/main.hpp"

// 1. Приложение должно:
//   a. Подключать и использовать библиотеку, реализованную в Части 1, для
//   записи сообщений в журнал.
// 		В консоли принимать сообщение и уровень важности этого сообщения
// от пользователя. Уровень важности может 		отсутствовать. 	 b.
// Передавать принятые данные от пользователя в отдельный поток для записи в
// журнал. Передача данных должна 		быть потокобезопасной. 	 c.
// Ожидать нового ввода от пользователя после передачи данных.
// 2. Параметрами приложения должны быть имя файла журнала и уровень важности
// сообщения по умолчанию.
// 3. Внутреннюю логику приложения придумать самостоятельно.

using namespace std;
void init(std::string& new_name, importance& new_imp) {
  bool status = true;

  cout << "Введите имя журнала (формат \".txt\" устанавливается автоматически):"
       << endl;
  while (status) {
    getline(cin, new_name);
    if (new_name.empty()) {
      cout << "Поле не может быть пустым, введите имя журнала:" << endl;
    } else {
      status = false;
    }
  }

  cout << "Введите уровень важности по умолчанию (от 1 до 3 включительно), где "
          "1 - наименьшая важность, а 3 - наибольшая важность, или Enter для "
          "значения по умолчанию (1): "
       << endl;
  set_imp(new_imp);
}

std::string str_tolower(std::string s) {
  transform(s.begin(), s.end(), s.begin(),
            [](unsigned char c) { return tolower(c); });
  return s;
}

void set_imp(importance& new_imp) {
  string input_str;
  int imp = 0;

  while (true) {
    getline(cin, input_str);

    if (input_str.empty()) {
      cout << "Установлен уровень важности по умолчанию (" << new_imp << ")"
           << endl;
      return;
    }

    stringstream ss(input_str);
    if (ss >> imp) {
      if (imp < 1 || imp > 3) {
        cout << "Введено неверное значение, введите цифру (минимальное "
                "значение: 1, максимальное значение: 3)"
             << endl;
      } else {
        cout << "Установлен уровень важности (" << imp << ")" << endl;
        break;
      }
    } else {
      cout << "Введено неверное значение, введите цифру (минимальное значение: "
              "1, максимальное значение: 3)"
           << endl;
    }
  }

  switch (imp) {
    case 1:
      new_imp = low;
      break;
    case 2:
      new_imp = medium;
      break;
    case 3:
      new_imp = high;
      break;
  }
}

std::optional<size_t> set_index(size_t& size) {
  string input_index;
  size_t index = 0;

  cout << "Введите номер записи, текущее количество записей: " << size << endl;
  while (true) {
    getline(cin, input_index);

    if (input_index.empty()) {
      cout << "Поле не может быть пустым, введите номер записи (от 1 до "
           << size << " включительно) или введите \"exit\" для выхода в меню"
           << endl;
      continue;
    }

    if (str_tolower(input_index) == "exit") return nullopt;

    stringstream ss(input_index);

    if (ss >> index) {
      if (index < 1 || index > size) {
        cout << "Введено неверное значение, введите номер записи (от 1 до "
             << size << " включительно) или введите \"exit\" для выхода в меню"
             << endl;
      } else {
        break;
      }
    } else {
      cout << "Введено неверное значение, введите номер записи (от 1 до "
           << size << " включительно) или введите \"exit\" для выхода в меню"
           << endl;
    }
  }
  return --index;
}

void input_option(int& option) {
  string input;
  getline(cin, input);

  if (!input.empty()) {
    stringstream ss(input);
    if (!(ss >> option)) {
      option = 0;
    }
  }
}

void check_message(loggingMessages& mes) {
  size_t size = mes.size();
  if (!size) {
    cout << "Журнал пуст" << endl;
    return;
  }

  optional<size_t> index = nullopt;

  index = set_index(size);
  if (index == nullopt) {
    return;
  }

  cout << "Сообщение в записи " << index.value() + 1 << ": " << "\""
       << mes[index.value()].getText() << "\"" << endl;
}

void input_message(loggingMessages& mes) {
  string input_1;
  importance imp;
  cout << "Введите текст для добавления в журнал, или введите \"exit\" для "
          "выхода в меню:"
       << endl;
  while (true) {
    imp = mes.get_default_imp();
    getline(cin, input_1);
    if (input_1.empty())
      cout << "Поле не может быть пустым, введите текст для добавления в "
              "журнал, или введите \"exit\" для выхода в меню:"
           << endl;
    else {
      if (str_tolower(input_1) == "exit") break;

      cout << "Введите уровень важности (от 1 до 3 включительно), где 1 - "
              "наименьшая важность, а 3 - наибольшая важность, или Enter для "
              "значения по умолчанию ("
           << imp << "): " << endl;
      set_imp(imp);
      thread writer([&mes, input_1, imp]() { mes.push_back(input_1, imp); });
      writer.detach();

      cout << "Сообщение добавлено в журнал (уровень важности: " << imp << ")"
           << endl;
      cout << "Введите текст для добавления в журнал, или введите \"exit\" для "
              "выхода в меню:"
           << endl;
    }
  }
}

void input_default_importance(loggingMessages& mes) {
  importance new_imp = mes.get_default_imp();
  cout << "Введите уровень важности по умолчанию (от 1 до 3 включительно), где "
          "1 - наименьшая важность, а 3 - наибольшая важность, или Enter для "
          "значения по умолчанию (1): "
       << endl;
  set_imp(new_imp);
  mes.set_default_imp(new_imp);
}

void input_change_message(loggingMessages& mes) {
  size_t size = mes.size();
  if (!size) {
    cout << "Журнал пуст" << endl;
    return;
  }

  string input_3;
  importance imp;
  optional<size_t> index = nullopt;

  index = set_index(size);
  if (index == nullopt) {
    return;
  }

  cout << index.value() << endl;
  cout << "Текущее сообщение: " << mes[index.value()].getText() << endl
       << "Введите новое сообщение, для выхода в меню введите \"exit\":"
       << endl;

  while (true) {
    imp = mes.get_default_imp();
    getline(cin, input_3);
    if (input_3.empty()) {
      cout << "Поле не может быть пустым, введите текст для добавления в "
              "журнал, для выхода в меню введите \"exit\":"
           << endl;
    } else {
      if (str_tolower(input_3) == "exit") break;

      cout << "Введите уровень важности (от 1 до 3 включительно), где 1 - "
              "наименьшая важность, а 3 - наибольшая важность, или Enter для "
              "значения по умолчанию ("
           << imp << "): " << endl;
      set_imp(imp);

      thread writer([&mes, index, input_3, imp]() {
        mes[index.value()].setText(input_3);
        mes[index.value()].setImp(imp);
      });
      writer.detach();

      cout << "Сообщение в журнале изменено (уровень важности: " << imp << ")"
           << endl;
      break;
    }
  }
}

void input_delete_message(loggingMessages& mes) {
  size_t size = mes.size();
  if (!size) {
    cout << "Журнал пуст" << endl;
    return;
  }

  string input_3;
  optional<size_t> index = 0;

  index = set_index(size);
  if (index == nullopt) return;

  thread writer([&mes, index]() { mes.erase(index.value()); });
  writer.detach();
}

void menu_loop(loggingMessages& mes) {
  bool status = true;
  for (int option = 0; status; option = 0) {
    cout << "Введите цифру выбора действия:" << endl;
    cout << "1 - Посмотреть количество записей в журнале" << endl;
    cout << "2 - Посмотреть запись в журнале по номеру записи" << endl;
    cout << "3 - Добавить запись в журнал" << endl;
    cout << "4 - Изменить уровень доступности по умолчанию (минимальное "
            "значение: 1, максимальное значение: 3)"
         << endl;
    cout << "5 - Изменить запись по индексу" << endl;
    cout << "6 - Удалить запись по индексу" << endl;
    cout << "7 - Завершение работы" << endl;

    input_option(option);

    switch (option) {
      case 1:
        cout << "Выбрано действие 1" << endl;
        cout << "Количество записей в журнале: " << mes.size() << endl;
        break;
      case 2:
        cout << "Выбрано действие 2" << endl;
        check_message(mes);
        break;
      case 3:
        cout << "Выбрано действие 3" << endl;
        input_message(mes);
        break;
      case 4:
        cout << "Выбрано действие 4" << endl;
        input_default_importance(mes);
        break;
      case 5:
        cout << "Выбрано действие 5" << endl;
        input_change_message(mes);
        break;
      case 6:
        cout << "Выбрано действие 6" << endl;
        input_delete_message(mes);
        break;
      case 7:
        cout << "Выбрано действие 7" << endl;
        status = false;
        break;
      default:
        cout << "Введено неверное значение" << endl;
        break;
    }
    cout << endl;
  }
  thread writer([&mes]() { mes.saveToFile(); });
  writer.join();
}

int main() {
  string str;
  importance imp = low;
  init(str, imp);

  loggingMessages mes(str, imp);

  ifstream file(str + ".txt");
  if (file.is_open()) {
    thread writer([&mes]() { mes.loadFromFile(); });
    writer.join();
  }

  menu_loop(mes);
  return 0;
}
